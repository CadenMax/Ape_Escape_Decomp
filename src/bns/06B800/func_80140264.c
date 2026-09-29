#include "ctx.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    s32 unk74;
    u8 pad78[0x7F - 0x78];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    AnimFrame *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xC8 - 0xB2];
    u8 unkC8;
    u8 unkC9;
    s8 unkCA;
    u8 padCB[0xE0 - 0xCB];
    u32 unkE0;
} Entity;

extern Entity D_800E6A20_zako[];
extern u16 D_800AE9D0;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80051EB8(Entity *, s32);
extern void func_8005698C(Entity *);
extern void func_80140234(Entity *, Entity *);
extern void func_801401E8(Entity *);
extern void Obj_Countdown_800558AC(Entity *, s32);

void func_80140264(Entity *arg0) {
    Entity *sp;
    u32 rnd;
    s32 n;

    sp = &D_800E6A20_zako[arg0->unkCA];
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkB0 = 0x44;
        arg0->unkA0 = 0;
        arg0->unkC8 = 0xC;
        arg0->unkE0 |= 0x42000;
        arg0->unk74 = func_80057160(arg0, 6, 0x45);
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88->unk0;
        arg0->unkE0 |= 8;
    }
    if (sp->unkC8 != 0) {
        arg0->unkC8 = 0xA;
    } else {
        arg0->unkC8 = 0;
    }
    if (sp->unk80 == 6) {
        func_80051EB8(arg0, 0);
    }
    func_8005698C(arg0);
    func_80140234(arg0, sp);
    func_801401E8(arg0);
    if (arg0->unkC9 != 0) {
        arg0->unkC9--;
        return;
    }
    if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2) {
        rnd = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = rnd;
        n = (rnd >> 8) & 3;
        switch (n) {
        case 0:
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[2].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        case 1:
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        case 2:
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        default:
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[3].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        }
    }
}
