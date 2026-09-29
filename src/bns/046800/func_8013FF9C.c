#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    s32 unk74;
    u8 pad78[0x7F - 0x78];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    u16 *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xCA - 0xB2];
    s8 unkCA;
    u8 padCB[0xE0 - 0xCB];
    u32 unkE0;
} Entity;

extern Entity D_800E6A20_zako[];
extern s32 D_80141868;

extern s32 func_80057160(Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80051EB8(Entity *, s32);
extern void func_8013FF44(Entity *, Entity *);
extern void func_8013FEF8(Entity *);

void func_8013FF9C(Entity *arg0) {
    Entity *e;

    e = &D_800E6A20_zako[arg0->unkCA];
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkB0 = 0x44;
        arg0->unkA0 = 0;
        arg0->unkE0 |= 0x42000;
        arg0->unk74 = func_80057160(arg0, 6, 0x45);
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0];
        arg0->unkE0 |= 8;
    }
    if (e->unk80 == 3) {
        func_80051EB8(arg0, 0);
    }
    func_8013FF44(arg0, e);
    func_8013FEF8(arg0);
    switch (arg0->unk80) {
    case 1:
        if (e->unk80 == 4) {
            arg0->unk80 = 2;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[4];
            Obj_PlaySE_80055424(arg0, 0x52);
        }
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F * 2 + 1]) {
            D_80141868 = 1;
            arg0->unk80 = 3;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[2];
        }
        break;
    case 3:
        if (e->unk80 != 2) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0];
        }
        break;
    }
}
