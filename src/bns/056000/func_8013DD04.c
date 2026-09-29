#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);
extern void Camera_Shake_80048A20(s32);

void func_8013DD04(Entity *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F * 2];
    if ((temp == arg1) || (temp == arg2)) {
        Obj_PlaySE_80055424(arg0, 0x43);
        Camera_Shake_80048A20(0);
    }
}
