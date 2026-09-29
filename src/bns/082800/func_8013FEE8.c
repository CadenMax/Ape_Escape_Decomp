#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u8 unk24[4];
    s32 unk28;
    u8 unk2C[0x7C - 0x2C];
    s8 unk7C;
    u8 unk7D[0x8F - 0x7D];
    u8 unk8F;
    u8 unk90[0xC8 - 0x90];
    u8 unkC8;
} Entity;

typedef struct Globals {
    u8 unk00[0x5C];
    u16 unk5C;
} Globals;

extern Globals D_80144690;

extern s32 func_8008850C(s32, s32, void *);
extern void func_800881F8(s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern void func_8013FE00(Entity *, s32);
extern void func_80051DEC(Entity *);

s32 func_8013FEE8(Entity *arg0) {
    Globals *g = &D_80144690;

    switch (arg0->unk8F) {
    case 0:
        g->unk5C++;
        if (g->unk5C == 1) {
            arg0->unk7C = func_8008850C(0x70AE, 0x1000, arg0->unk24);
        } else if (g->unk5C == 0x18) {
            func_800881F8(arg0->unk7C);
            Obj_PlaySE_80055424(arg0, 0x5C);
        }
        if (g->unk5C < 0x14) {
            func_8013FE00(arg0, 0);
        } else {
            func_8013FE00(arg0, 1);
        }
        if (g->unk5C >= 0x27) {
            arg0->unkC8 = 0xA;
            arg0->unk8F = 1;
            arg0->unk7C = func_8008850C(0x70AE, 0x1000, arg0->unk24);
            func_80051DEC(arg0);
            Obj_Countdown_800558AC(arg0, 0xD);
            return 0;
        }
        return 0;
    case 1:
        func_8013FE00(arg0, 1);
        arg0->unk28 -= 8;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_800881F8(arg0->unk7C);
            arg0->unk8F = 2;
        }
        return 0;
    case 2:
        if (g->unk5C >= 0x37) {
            return 1;
        }
        g->unk5C++;
        if (g->unk5C == 0x18) {
            Obj_PlaySE_80055424(arg0, 0x5E);
        }
        return 0;
    }
    return 0;
}
