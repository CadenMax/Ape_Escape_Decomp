#include "ctx.h"

typedef struct Unk88 {
    char pad[0x28];
    u16 unk28;
} Unk88;

typedef struct Actor {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x5C - 0x54];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Unk88 *unk88;
} Actor;

extern void Obj_PlaySE_80055424(Actor *, int);

int func_801401F8(Actor *arg0) {
    if ((arg0->unk50 >> 0x1C) == 6) {
        arg0->unk80 = 8;
        arg0->unk7F = 0xA;
        arg0->unk5C = arg0->unk88->unk28;
        Obj_PlaySE_80055424(arg0, 0xB5);
    }
}
