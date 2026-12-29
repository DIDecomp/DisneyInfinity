#ifndef REVOLUTION_AX_CL_H
#define REVOLUTION_AX_CL_H

#include <revolution/AX/AXVPB.h>
#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AX_MAX_VOLUME 32768
#define AX_CL_MAX_CMD 64
#define AX_CL_SIZE (AX_CL_MAX_CMD * sizeof(u16))

typedef enum {
    AX_OUTPUT_STEREO,
    AX_OUTPUT_SURROUND,
    AX_OUTPUT_DPL2
} AXOutputMode;

extern u32 __AXClMode;

void __AXClInit(void);
void __AXClQuit(void);

s32 __AXGetNumVoices(void);
void __AXServiceVPB(AXVPB* vpb);
void __AXDumpVPB(AXVPB* vpb);
void __AXSyncPBs(u32 baseCycles);
AXPB* __AXGetPBs(void);

u32 __AXGetCommandListCycles(void);
void* __AXGetCommandListAddress(void);
void __AXWriteToCommandList(u16 cmd);
void __AXNextFrame(void* surround, void* lr, void* rmt);

void AXSetMode(u32 mode);
u32 AXGetMode();

u16 AXGetAuxAReturnVolume();
u16 AXGetAuxBReturnVolume();
u16 AXGetAuxCReturnVolume();

void AXSetMasterVolume(u16 volume);

void AXSetAuxAReturnVolume(u16 volume);
void AXSetAuxBReturnVolume(u16 volume);
void AXSetAuxCReturnVolume(u16 volume);

#ifdef __cplusplus
}
#endif

#endif  // REVOLUTION_AX_CL_H
