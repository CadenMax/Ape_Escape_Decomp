#include "ctx.h"

typedef struct Target {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Target;

typedef struct Actor {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x50 - 0x30];
    u32 unk50;
    u8 pad54[0x80 - 0x54];
    u8 unk80;
    u8 unk81;
    u8 pad82[2];
    u8 unk84;
    u8 pad85[0x8F - 0x85];
    u8 unk8F;
} Actor;

typedef struct D_801413F0_s {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} D_801413F0_s;

typedef struct {
    u8 unk0;
    u8 unk1;
} Lives;

extern D_801413F0_s D_801413F0;
extern Lives D_800E7860;

extern Target *func_800721D0(s32);
extern void func_800525C0(Actor *, Target *);
extern void func_8005242C(Actor *, Target *);
extern void func_800573C0(Actor *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8013E020(Actor *arg0) {
    Target *t;

    if (arg0->unk80 == 1 || arg0->unk80 == 2) {
        return;
    }
    if (D_801413F0.unk04 != 0) {
        return;
    }
    if (D_801413F0.unk00 == 2) {
        return;
    }
    if ((arg0->unk50 >> 28) != 0xB) {
        return;
    }
    t = func_800721D0((u16)arg0->unk50 & 0xFFF);
    if ((t->unk24 & 0xFF00) == 0xD00) {
        return;
    }
    func_800525C0(arg0, t);
    if (arg0->unk81 == 0) {
        func_8005242C(arg0, t);
        D_801413F0.unk00 = 2;
        D_801413F0.unk08 = 0;
        D_801413F0.unk0C = 0;
        D_800E7860.unk1--;
    } else {
        D_801413F0.unk00 = 1;
    }
    D_801413F0.unk10 = arg0->unk8F;
    D_801413F0.unk04 = 0x14;
    D_801413F0.unk14 = 1;
    arg0->unk84 = 0x14;
    func_800573C0(arg0, (s16)(t->unk0 - arg0->unk24), (s16)(t->unk4 - arg0->unk28), (s16)(t->unk8 - arg0->unk2C));
    Obj_PlaySE_80055424(arg0, 0x15);
    Obj_PlaySE_80055424(arg0, 0xB1);
}
