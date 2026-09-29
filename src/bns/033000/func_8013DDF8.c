#include "ctx.h"

typedef struct Unk88 {
    u8 unk0[0x8];
    u16 unk8;
} Unk88;

typedef struct Entity8013DDF8 {
    u8 unk0[0x5C];
    s16 unk5C;
    s16 unk5E;
    u8 unk60[0x1F];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82[0x6];
    Unk88 *unk88;
    u8 unk8C[0x1E];
    s16 unkAA;
} Entity8013DDF8;

extern s32 D_80141158;
extern s32 D_80141160;

extern void Obj_PlaySE_80055424(Entity8013DDF8 *, s32);

void func_8013DDF8(Entity8013DDF8 *arg0) {
    Unk88 *p;
    s32 count;
    u8 next;

    if ((D_80141158 != 0) && (arg0->unk80 != 2)) {
        p = arg0->unk88;
        count = arg0->unk81;
        arg0->unk80 = 2;
        arg0->unk7F = 2;
        arg0->unk5C = p->unk8;
        arg0->unk5E = 2;
        if (count != 0) {
            next = count - 1;
            arg0->unk81 = next;
            if (next == 0) {
                D_80141160 = (arg0->unkAA + 0x800) % 0x1000;
                Obj_PlaySE_80055424(arg0, 0x4E);
            }
        }
    }
    D_80141158 = 0;
}
