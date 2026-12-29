#include "infinity/unk_008000.h"
#include "revolution/OS/OSError.h"
#include "revolution/OS/OSLink.h"
#include "revolution/OS/OSThread.h"
#include "revolution/OS/OSTime.h"
#include "revolution/types.h"

#include "infinity/main.h"

// elsewhere //
void fn_8008ACE8(u32);

u32 fn_803F1400(char *file, void *arg2);
u32 fn_803F1670(void *arg1, void *arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
u32 fn_803F1960(void *arg1);
u32 fn_803F5CD0(void *arg1);

void fn_80408A10(OSModuleInfo *);
void fn_804081E0(OSModuleInfo *);

extern "C"
u32 *VIGetCurrentFrameBuffer(void);
// //

// rodata
const UnkStruct2 lbl_80486558[] = {
    { 0x2E, 0xB480B480 },
    { 0x2D, 0xA22CA28E },
    { 0x2E, 0x839C832C },
    { 0x2E, 0x7048703A },
    { 0x2E, 0x54B854C6 },
    { 0x2D, 0x416441D4 },
    { 0x2E, 0x23D42372 },
};

const UnkStruct2 lbl_80486590[] = {
    { 0x2E, 0x23D42372 },
    { 0x2D, 0x10801080 },
    { 0x2E, 0x54B854C6 },
    { 0x2E, 0x10801080 },
    { 0x2E, 0x839C832C },
    { 0x2D, 0x10801080 },
    { 0x2E, 0xB480B480 },
};

const UnkStruct2 lbl_804865C8[] = {
    { 0x3A, 0x10AD1094 },
    { 0x39, 0xEB80EB80 },
    { 0x39, 0x109E105F },
    { 0x39, 0x10801080 },
    { 0x0F, 0x08800880 },
    { 0x0F, 0x10801080 },
    { 0x0F, 0x18801880 },
    { 0x2E, 0x10801080 },
};

const u32 lbl_80486608[] = {
    0x140, 0x7, (u32)lbl_80486558,
    0x028, 0x7, (u32)lbl_80486590,
    0x078, 0x8, (u32)lbl_804865C8,
    0
};

// data
// UnkFunc lbl_804BD830[] = { NULL, NULL, fn_80408A10, fn_804081E0, OSNotifyLink, OSNotifyLink };

// sbss
u8 lbl_804BC77A;
u8 lbl_804BC77B;

void fn_800082C0(u32 *input) {
    UnkStruct3 *unk3;
    u32 i, j, k;
    UnkStruct2 *unk2;
    u32 l;

    // i = r10, r4
    for (i = 0; i < 3; i++) {
        unk3 = &((UnkStruct3 *)lbl_80486608)[i];
        for (j = 0; j < unk3->unk00; j++) {
            for (k = 0; k < unk3->unk04; k++) {
                unk2 = &unk3->unk08[k];
                for (l = 0; l < unk2->unk00; l++) {
                    *input++ = unk2->unk04;
                }
            }
        }
    }
}

u32 fn_80008358(void) {
    Unk008000Struct *unk = lbl_804BC764;
    unk->unkV0C();

    while (!lbl_804BC77B) {
        fn_8008ACE8(8);
        unk->unkV14();
    }

    fn_800082C0(VIGetCurrentFrameBuffer());

    unk->unkV10();

    return 0;
}

int main(int argc, char *argv[]) {

}

// void fn_80008440(UnkFunc **func) {
//     *func = &lbl_804BD830[0];
// }

u32 fn_8000849C(void) {
    return 1;
}

void fn_80009F60(UnkStruct *unk) {
    unk->unk00 = 0;
    unk->unk04 = NULL;
}

u32 fn_80009FBC(UnkStruct *unk, char *file) {
    if (unk->unk00) {
        return 0;
    }

    if (!fn_803F1400(file, &unk->unk08)) {
        return 0;
    }

    unk->unk00 = 1;
    return 1;
}

s32 fn_8000A064(UnkStruct *unk) {
    if (unk->unk00) {
        return unk->unk3C;
    }

    return 0;
}

u32 fn_8000A080(UnkStruct *unk) {
    if (!unk->unk00) return 0;

    if (unk->unk04 && *unk->unk04 != 0) {
        return 0;
    }

    return fn_803F5CD0(&unk->unk08) != 0;
}

u32 fn_8000A0E0(UnkStruct *unk, void *arg2, u32 arg3, u32 arg4) {
    if (fn_8000A198(unk, arg2, arg3, arg4) == 0) return 0;

    while (fn_8000A080(unk)) {
         OSSleepTicks(OS_USEC_TO_TICKS(50ll));
    }

    return fn_803F1960(&unk->unk08) - arg3 == 0;
}

u32 fn_8000A198(UnkStruct *unk, void *arg2, u32 arg3, u32 arg4) {
    if (!unk->unk00) return 0;

    if (fn_803F1670(&unk->unk08, arg2, arg3, arg4, 0, 2) != 0) {
        return 1;
    }

    return 0;
}
