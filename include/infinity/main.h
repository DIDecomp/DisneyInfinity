#ifndef INFINITY_MAIN_H
#define INFINITY_MAIN_H

#include "revolution/OS/OSLink.h"

typedef void (*UnkFunc)(OSModuleInfo *);
typedef struct UnkStruct {
    u8 unk00;
    u8 *unk04;
    u32 unk08;
    u8 unk0C[0x3C - 0x0C];
    s32 unk3C;
} UnkStruct;
typedef struct UnkStruct2 {
    u32 unk00;
    u32 unk04;
} UnkStruct2;
typedef struct UnkStruct3 {
    u32 unk00;
    u32 unk04;
    UnkStruct2 *unk08;
} UnkStruct3;

OSModuleHeader *fn_80008000(char *file);
void fn_80009F60(UnkStruct *unk);
void fn_80009F70(UnkStruct *unk, s32 arg2);
u32 fn_80009FBC(UnkStruct *unk, char *file);
s32 fn_8000A064(UnkStruct *unk);
void fn_8000A020(UnkStruct *unk);
u32 fn_8000A0E0(UnkStruct *unk, void *arg2, u32 arg3, u32 arg4);
u32 fn_8000A198(UnkStruct *unk, void *arg2, u32 arg3, u32 arg4);
void fn_8000A1E0(UnkStruct *unk, u32);

#endif
