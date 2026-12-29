#include "infinity/unk_008000.h"
#include "revolution/OS/OSError.h"
#include "revolution/OS/OSLink.h"
#include "revolution/OS/OSTime.h"

#include "infinity/main.h"

// elsewhere //
void *fn_8008AEA0(u32, u32, u32);
void fn_80089FE0(u32, u32);
void fn_8008AEDC(OSModuleHeader *);
void fn_8008AEEC(void *);
void fn_8008AEFC(OSModuleHeader *, u32, u32);

void fn_80461724(s64 time);
// //

// sbss
Unk008000Struct *lbl_804BC764 = NULL;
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
