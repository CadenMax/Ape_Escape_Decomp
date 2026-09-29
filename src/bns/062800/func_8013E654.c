#include "ctx.h"

typedef struct EntityAnim {
    u16 unk0;
    u16 unk2;
} EntityAnim;

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    EntityAnim *unk88;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013E654(Entity *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = (u16)arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if ((temp == arg1) || (temp == arg2)) {
        Obj_PlaySE_80055424(arg0, 0xB8);
    }
}
