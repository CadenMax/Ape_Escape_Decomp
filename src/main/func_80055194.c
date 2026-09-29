#include "ctx.h"

typedef struct Vec8 {
    s16 vx, vy, vz, pad;
} Vec8;

typedef struct {
    char pad00[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x44 - 0x2E];
    s16 unk44;
    s16 unk46;
    char pad48[0x50 - 0x48];
    u32 unk50;
    char pad54[0x5C - 0x54];
    u16 unk5C;
    char pad5E[0x7E - 0x5E];
    u8 unk7E;
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
    u16 unk8C;
    char pad8E[0xA0 - 0x8E];
    s16 unkA0;
    char padA2[0xCD - 0xA2];
    u8 unkCD;
    char padCE[0xE0 - 0xCE];
    u32 unkE0;
} Obj;

typedef struct {
    char pad0[0x812E];
    u16 unk812E;
} GameState;

extern GameState D_800EC410;
/* two overlay entry points that share one load address (level 0x51 / 0x52) */
extern void D_8013D6B8(s32, s32, s32);
extern void D_8013D6B8_lvl52(s32, s32, s32);
extern void D_80141418(s32, s32, s32);

extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern void func_80051F3C(Obj *);
extern void func_800A3820(void *, s32, s32);
extern void func_80083B78(s32, void *, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);

void func_80055194(Obj *o) {
    Vec8 sp10;
    Vec8 sp18;
    void (*fn)(s32, s32, s32);

    if (!((o->unkE0 >> 3) & 1)) {
        if (o->unk7E == 0x43) {
            o->unkCD = 1;
            o->unkA0 = 100;
            o->unk46 = 0x104;
            o->unkE0 &= ~0x1000;
            o->unk44 = 100;
        } else {
            o->unkA0 = 0;
            o->unkE0 = (o->unkE0 & ~0x1000) | 0x200;
        }
        if (o->unk8C != 0) {
            func_80058658(o, 0);
            func_8005868C(o, 1);
        }
        o->unk7F = 0;
        o->unk5C = *o->unk88;
        o->unkE0 |= 8;
    }
    if ((o->unk50 >> 28) == 0xB) {
        if (D_800EC410.unk812E == 0x51) {
            fn = D_8013D6B8;
        } else if (D_800EC410.unk812E == 0x52) {
            fn = D_8013D6B8_lvl52;
        } else {
            fn = D_80141418;
        }
        fn(o->unk24, o->unk28, o->unk2C);
        func_80051F3C(o);
        func_800A3820(&sp18, 0, 8);
        sp18.vx = o->unk24;
        sp18.vy = o->unk28 - 0x40;
        sp18.vz = o->unk2C;
        sp10 = sp18;
        func_80083B78(2, &sp10, 2, 0);
        Obj_PlaySE_80055424(o, 0x69);
        Obj_PlaySE_80055424(o, 0x7A);
    }
}
