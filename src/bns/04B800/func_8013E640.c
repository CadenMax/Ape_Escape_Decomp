#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x2C - 0x26];
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    u16 *unk88;
} Entity;

extern s16 func_80056C78(Entity *, s32, s32, s32);
extern void func_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern u8 D_80140A74[];

void func_8013E640(Entity *arg0) {
    s16 sp[3];

    if (arg0->unk7F == 3) {
        if (arg0->unk5C == *(u16 *)((u8 *)arg0->unk88 + arg0->unk7F * 4) + 0x1F) {
            sp[0] = arg0->unk24;
            sp[1] = func_80056C78(arg0, 0, 0, 0);
            sp[2] = arg0->unk2C;
            func_800702E4(sp, D_80140A74, 1, 0, 0);
            Obj_PlaySE_80055424(arg0, 0x4B);
        }
    }
}
