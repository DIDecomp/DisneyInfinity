#ifndef INFINITY_UNK_008000
#define INFINITY_UNK_008000

#include "revolution/OS/OSLink.h"

OSModuleHeader *fn_80008000(char *file);
void fn_80008188();

struct Unk008000Struct {
    virtual void unkV08();
    virtual void unkV0C();
    virtual void unkV10();
    virtual void unkV14();
};

extern Unk008000Struct *lbl_804BC764;

#endif
