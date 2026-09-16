#include "ctx.h"

typedef struct {
    u8 pad0[0x1E];
    s16 unk1E;
    u8 pad20[0x8];
    s32 unk28;
    u8 pad2C[0x1A];
    s16 unk46;
    u8 pad48[0x36];
    u8 unk7E;
    u8 pad7F[0x61];
    u32 flag0:1;
    u32 flag1:1;
    u32 flag2:1;
    u32 flag3:1;
} Obj;

void func_8013FD80(Obj *obj) {
    s32 base;

    if (obj->unk7E == 0x67) {
        base = 0x118;
    } else if (obj->unk7E == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }
    if (obj->flag2) {
        obj->unk46 = base;
    } else {
        obj->unk46 = (obj->unk28 - obj->unk1E) * 2 + base;
    }
}
