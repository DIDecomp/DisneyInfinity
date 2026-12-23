#include "revolution/OS/OSLink.h"
#include "revolution/OS/OSThread.h"
#include "revolution/OS/OSTime.h"
#include "revolution/types.h"

// elsewhere //
void fn_80408A10(OSModuleInfo *);
void fn_804081E0(OSModuleInfo *);

void *fn_8008AEA0(u32, u32, u32);
void fn_80089FE0(u32, u32);
void fn_8008AEDC(OSModuleHeader *);
void fn_8008AEEC(void *);
void fn_8008AEFC(OSModuleHeader *, u32, u32);

u32 fn_803F1400(char *file, void *arg2);
u32 fn_803F1670(void *arg1, OSModuleHeader *arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
u32 fn_803F1960(void *arg1);
u32 fn_803F5CD0(void *arg1);

void fn_80461724(s64 time);
// //

// main.h //
typedef void (*UnkFunc)(OSModuleInfo *);
typedef struct UnkStruct {
    u8 unk00;
    u8 *unk04;
    u32 unk08;
    u8 unk0C[0x3C - 0x0C];
    s32 unk3C;
} UnkStruct;

OSModuleHeader *fn_80008000(char *file);
void fn_80009F60(UnkStruct *unk);
void fn_80009F70(UnkStruct *unk, s32 arg2);
u32 fn_80009FBC(UnkStruct *unk, char *file);
s32 fn_8000A064(UnkStruct *unk);
void fn_8000A020(UnkStruct *unk);
u32 fn_8000A0E0(UnkStruct *unk, void *arg2, u32 arg3, u32 arg4);
u32 fn_8000A198(UnkStruct *unk, OSModuleHeader *arg2, u32 arg3, u32 arg4);
void fn_8000A1E0(UnkStruct *unk, u32);
// //


UnkFunc lbl_804BD830[] = { NULL, NULL, fn_80408A10, fn_804081E0, OSNotifyLink, OSNotifyLink };

OSModuleHeader *lbl_804BC770 = NULL;

OSModuleHeader *fn_80008000(char *file) {
    UnkStruct unk;
    OSModuleHeader *moduleHeader;
    u32 ret;
    u32 unk_r29;
    u32 unk_r28;
    u32 unk_r30;
    u32 unk_r5;
    u32 unk_r6;
    u32 unk_r4;
    u32 check;
    u32 unk_r0;

    fn_80009F60(&unk);
    fn_80009FBC(&unk, file);
    moduleHeader = (OSModuleHeader *)fn_8008AEA0(0x60, 0x80, 0x20);

    fn_8000A0E0(&unk, moduleHeader, 0x60, 0);
    ret = fn_8000A064(&unk);

    unk_r28 = unk_r29 = (ret + 0x1F) & ~0x1F;
    unk_r5 = ((u32)moduleHeader + unk_r29);

    unk_r6 = ((u32)moduleHeader + moduleHeader->fixSize);
    check = unk_r6 / moduleHeader->bssAlign;
    check = unk_r6 - (check * moduleHeader->bssAlign);
    if (check != 0) {
        unk_r0 = moduleHeader->bssAlign - 1;
        unk_r0 = (unk_r6 & ~unk_r0) + moduleHeader->bssSize + moduleHeader->bssAlign;
        if (unk_r0 > unk_r5) {
            unk_r28 += unk_r0 - unk_r5;
        }
    }
    fn_80089FE0(0x80, 0x20);
    fn_8008AEDC(moduleHeader);
    fn_8000A1E0(&unk, 0);
    moduleHeader = (OSModuleHeader *)fn_8008AEA0(unk_r28, 0x80, 0x20);
    unk_r30 = (u32)moduleHeader + unk_r28;
    fn_8000A0E0(&unk, moduleHeader, unk_r29, 0);
    fn_8000A020(&unk);

    unk_r4 = ((u32)moduleHeader + moduleHeader->fixSize);
    if (((u32)moduleHeader + moduleHeader->fixSize) - unk_r4 / moduleHeader->bssAlign * moduleHeader->bssAlign != 0) {
        unk_r4 = moduleHeader->bssAlign + (unk_r4 & ~(moduleHeader->bssAlign - 1));
    }
    unk_r28 = unk_r4 + ((moduleHeader->bssSize + 0x1F) & ~0x1F);
    OSLinkFixed(&moduleHeader->info, (void*)unk_r4);

    if (unk_r28 < unk_r30) {
        fn_8008AEFC(moduleHeader, (u32)(unk_r28 - (u32)moduleHeader), 0);
    }
    fn_80089FE0(0x80, 0x20);
    lbl_804BC770 = moduleHeader;

    fn_80009F70(&unk, -1);
    return moduleHeader;
}

void fn_80008188() {
    UnkStruct unk;
    void *stringTable = NULL;
    u32 ret;
    s32 unk_r31;
    OSModuleHeader *moduleHeader;

    fn_80009F60(&unk);
    ret = fn_80009FBC(&unk, "Game-M2.consumer.wii.str"); // lbl_80486500

    if (ret != 0) {
        unk_r31 = (fn_8000A064(&unk) + 0x1F) & ~0x1F;
        if (unk_r31 > 0) {
            stringTable = fn_8008AEA0(unk_r31, 0x80, 0x20);
            fn_8000A0E0(&unk, stringTable, unk_r31, 0);
            fn_8000A020(&unk);
            OSSetStringTable(stringTable);
        }
    } else {
        OSReport("Unable to load .rel symbols file\n");
    }

    moduleHeader = fn_80008000("GameRel.consumer.wii.rel");
    ((void (*)())moduleHeader->prolog)();
    fn_8008AEEC(stringTable);
    fn_80009F70(&unk, -1);
}

void fn_80008260(void) {
    s64 end, start = OSGetTime();
    fn_80008188();
    end = OSGetTime();

    fn_80461724(OS_TICKS_TO_MSEC(end - start));
}

int main(int argc, char *argv[]) {

}

void fn_80008440(UnkFunc **func) {
    *func = &lbl_804BD830[0];
}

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

u32 fn_8000A198(UnkStruct *unk, OSModuleHeader *arg2, u32 arg3, u32 arg4) {
    if (!unk->unk00) return 0;

    if (fn_803F1670(&unk->unk08, arg2, arg3, arg4, 0, 2) != 0) {
        return 1;
    }

    return 0;
}
