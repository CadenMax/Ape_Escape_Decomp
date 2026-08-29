#include "ctx.h"

typedef struct Obj {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x54];
    s8 unk7C;
} Obj;

extern s32 func_8008850C(s32, s32, void *);

void func_8013E674(Obj *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = func_8008850C(0x705D, 0x1000, &obj->unk24);
    }
}
