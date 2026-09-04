#include "ctx.h"

typedef struct Obj8013EA9C {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x54];
    s8 unk7C;
} Obj8013EA9C;

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013EA9C(Obj8013EA9C *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = func_8008850C(0x705D, 0x1000, &obj->unk24);
    }
}
