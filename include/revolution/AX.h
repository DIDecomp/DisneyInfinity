#ifndef RVL_SDK_AX_H
#define RVL_SDK_AX_H
#ifdef __cplusplus
extern "C" {
#endif

#include "revolution/types.h"

#include <revolution/AX/AXAlloc.h>
#include <revolution/AX/AXAux.h>
#include <revolution/AX/AXCL.h>
#include <revolution/AX/AXComp.h>
#include <revolution/AX/AXOut.h>
#include <revolution/AX/AXPB.h>
#include <revolution/AX/AXProf.h>
#include <revolution/AX/AXSPB.h>
#include <revolution/AX/AXVPB.h>
#include <revolution/AX/DSPCode.h>

void AXInitEx(u32 outputBufferMode);
void __AXSPBInit(void);
void __AXSPBQuit(void);

#ifdef __cplusplus
}
#endif
#endif
