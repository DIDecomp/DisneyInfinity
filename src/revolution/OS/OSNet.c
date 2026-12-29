#include "revolution/IPC/ipcclt.h"
#include "revolution/OS/OS.h"
#include "revolution/SC/scapi.h"
#include "revolution/SC/scsystem.h"
#include "revolution/types.h"
#include <revolution/NWC24.h>
#include <revolution/OS.h>

static OSShutdownFunctionInfo ShutdownFuncInfo;

static s32 nwc24ShtRetryRest = 0;
static BOOL NWC24iIsRequestPending = 0;
static s32 nwc24ShtFd = -1;

void __OSInitNet(void) {
    s32 error;
    OSIOSRev rev;

    __OSGetIOSRev(&rev);

    if (rev.idLo <= 4 || rev.idLo == 9) {
        return;
    }

    error = NWC24iPrepareShutdown();
    if (error != 0) {
        if (error < 0) {
            OSReport("Failed to register network shutdown function. %d\n",
                     error);
        }

        error = NWC24SuspendScheduler();
        if (error < 0) {
            OSReport("Failed to suspend the WiiConnect24 scheduler. %d\n",
                     error);
        }
    }

    if (!__OSInIPL) {
        error = NWC24iSynchronizeRtcCounter(0);
        if (error != 0) {
            OSReport(
                "Failed to synchronize time with network resource managers. %d\n",
                error);
        }
    }
}

static BOOL NWC24Shutdown_(u32 final, u32 event);
static s32 NWC24iIoctlResourceManager_(const char* funcName, s32 fd, s32 type, void* in, s32 inSize, void* out, s32 outSize);
static s32 NWC24iCloseResourceManager_(const char* funcName, s32 fd);
static s32 NWC24iCloseResourceManagerAsync_(const char* funcName, s32 fd, void* callbackArg);
static s32 CheckCallingStatus(const char* funcName);
static s32 CallbackAsyncIpc(s32 result, void* arg);

static s32 NWC24iIoctlResourceManager_(const char* funcName, s32 fd, s32 type, void* in, s32 inSize, void* out, s32 outSize){
    if (IOS_Ioctl(fd, type, in, inSize, out, outSize) < 0) return -42;
    else return 0;
}

static s32 NWC24iCloseResourceManager_(const char* funcName, s32 fd){
    if (IOS_Close(fd) < 0) return -42;
    else return 0;
}

static s32 NWC24iOpenResourceManager_(const char* funcName, const char* path, s32* resultPtr, IPCOpenMode mode){
    if (!resultPtr) {
        return -3;
    }
    *resultPtr = IOS_Open(path, mode);


    if (*resultPtr < 0) {
        if (*resultPtr == -6) return -29;
        else return -42;
    } else {
        return 0;
    }
}

static s32 NWC24iIoctlResourceManagerAsync_(const char* funcName, s32 fd, s32 type, void* in, s32 inSize, void* out, s32 outSize, void* callbackArg){
    if (IOS_IoctlAsync(fd, type, in, inSize, out, outSize, CallbackAsyncIpc, callbackArg) < 0) return -42;
    else {
        NWC24iIsRequestPending = TRUE;
        return 0;
    }
}

NWC24Err NWC24iPrepareShutdown() {
    s32 result;

    result = 0;
    ShutdownFuncInfo.func = &NWC24Shutdown_;
    ShutdownFuncInfo.prio = 0x6e;
    OSRegisterShutdownFunction(&ShutdownFuncInfo);

    if (nwc24ShtFd < 0) {
        result = NWC24iOpenResourceManager_(__FUNCTION__, "/dev/net/kd/request", &nwc24ShtFd, 1);
    }
    nwc24ShtRetryRest = 5;

    if (result == 0) {
        result = 1;
    }
    return result;
}

static s32 GetRTC(s32* destPtr) {
    s64 time;
    u32 bias;
    u32 status;

    while(TRUE){
        status = SCCheckStatus();

        if (status == 2) {
            return -1;
        }
        if (status == 0) {
            bias = SCGetCounterBias();
            time = OSGetTime();
            *destPtr = OS_TICKS_TO_SEC(time) - bias;
            return 0;
        }
    }
}

static s32 NWC24iSetRtcCounter_(u32 rtc, u32 param_2);

DECL_WEAK NWC24Err NWC24iSynchronizeRtcCounter(BOOL val){
    s32 result;
    s32 rtc;

    result = GetRTC(&rtc);

    if (result != 0) {
        return result;
    }else{
        return NWC24iSetRtcCounter_(rtc, val != FALSE);
    }
}

static s32 CheckCallingStatus(const char* funcName){
    if (!OSGetCurrentThread()) return -1;
    else return 0;
}

DECL_WEAK s32 NWC24SuspendScheduler() {
    int iVar1;
    int iVar2;
    s32 local_18;
    static s32 susResult[8] ALIGN(32);

    iVar1 = CheckCallingStatus(__FUNCTION__);
    if (iVar1 < 0) return iVar1;

    iVar1 = NWC24iOpenResourceManager_(__FUNCTION__,"/dev/net/kd/request", &local_18, 0);
    if (0 <= iVar1) {
        iVar1 = NWC24iIoctlResourceManager_(__FUNCTION__, local_18, 1, 0, 0, susResult, sizeof(susResult));
        if (0 <= iVar1) {
            iVar1 = susResult[0];
        }
        iVar2 = NWC24iCloseResourceManager_(__FUNCTION__,local_18);
        if (iVar2 < 0) {
            iVar1 = iVar2;
        }
    }
    return iVar1;
}

DECL_WEAK s32 NWC24ResumeScheduler(){
    int iVar1;
    int iVar2;
    s32 local_18;
    static s32 susResult[8] ALIGN(32);

    iVar1 = CheckCallingStatus(__FUNCTION__);
    if ((-1 < iVar1)){
        iVar1 = NWC24iOpenResourceManager_(__FUNCTION__,"/dev/net/kd/request", &local_18,0);
        if(-1 < iVar1) {
        iVar1 = NWC24iIoctlResourceManager_(__FUNCTION__,local_18, 3, 0, 0, susResult, sizeof(susResult));
        if (-1 < iVar1) {
            iVar1 = susResult[0];
        }
        iVar2 = NWC24iCloseResourceManager_(__FUNCTION__,local_18);
        if (iVar2 < 0) {
            iVar1 = iVar2;
        }
        }
    }
    return iVar1;
}

NWC24Err NWC24iRequestShutdown(u32 param_1, NWC24Err* resultOut) {
    s32 uVar1;
    static s32 shtBuffer[8] ALIGN(32);
    static s32 shtResult[8] ALIGN(32);

    shtBuffer[0] = param_1;
    uVar1 = NWC24iIoctlResourceManagerAsync_(__FUNCTION__, nwc24ShtFd, 0x28, shtBuffer, 0x20, shtResult, 0x20, resultOut);
    return uVar1;
}

#pragma push
#pragma dont_inline on
static BOOL NWC24Shutdown_(u32 final, u32 event){
    static BOOL shuttingdown = FALSE;
    static NWC24Err result = NWC24_OK;

    int iVar1;

    if (final != FALSE) {
        return TRUE;
    }
    if (shuttingdown) {
        iVar1 = NWC24iIsRequestPending;

        if (iVar1 != 0) {
            return FALSE;
        }
        if (result >= 0) {
            return TRUE;
        }
        if (nwc24ShtRetryRest > 0) {
            shuttingdown = FALSE;
            nwc24ShtRetryRest--;
        } else {
            OSReport("NWC24Shutdown_: Give up!\n");
            return TRUE;
        }

    } else {
        iVar1 = NWC24iRequestShutdown(event, &result);
        if (0 <= iVar1) {
            shuttingdown = TRUE;
        }
    }

    return FALSE;
}
#pragma pop

DECL_WEAK u32 nwc24TimeCommonResult[8] ALIGN(32);
DECL_WEAK u32 nwc24TimeCommonBuffer[8] ALIGN(32);

static s32 NWC24iSetRtcCounter_(u32 rtc, u32 param_2) {
    s32 result;
    s32 iVar2;
    s32 ipcResult;

    result = CheckCallingStatus(__FUNCTION__);
    if (result < 0){
        return result;
    }

    result = NWC24iOpenResourceManager_(__FUNCTION__, "/dev/net/kd/time", &ipcResult, IPC_OPEN_NONE);
    if(result >= 0) {
        nwc24TimeCommonBuffer[0] = rtc;
        nwc24TimeCommonBuffer[1] = param_2;

        result = NWC24iIoctlResourceManager_(__FUNCTION__, ipcResult, 0x17, nwc24TimeCommonBuffer, 0x20, nwc24TimeCommonResult, 0x20);
        if (result >= 0) {
            result = nwc24TimeCommonResult[0];
        }

        iVar2 = NWC24iCloseResourceManager_(__FUNCTION__, ipcResult);
        if (result >= 0) {
            result = iVar2;
        }
    }

    return result;
}

static s32 CallbackAsyncIpc(s32 result, void* arg){
    if (arg != NULL) {
        *(s32*)arg = result;
    }
    NWC24iIsRequestPending = FALSE;
    return 0;
}
