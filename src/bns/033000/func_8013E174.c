#include "ctx.h"

typedef struct Node {
    u16 unk0;
    u16 unk2;
} Node;

typedef struct Entity {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[8];
    Node *unk88;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013E174(Entity *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if (temp == arg1) {
        arg1 = 0xAC;
    } else if (temp == arg2) {
        arg1 = 0xAD;
    } else {
        return;
    }
    Obj_PlaySE_80055424(arg0, arg1);
}
