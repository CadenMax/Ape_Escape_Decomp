#include "ctx.h"

typedef struct UnkHeader {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} UnkHeader;

typedef struct Obj {
    u8 pad0[0x14];
    void *unk14;
    u32 *unk18;
    u8 pad1C[0x60 - 0x1C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 pad66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x8E - 0x6E];
    u8 unk8E;
    u8 unk8F;
    u8 unk90[0x1C];
} Obj;

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern Obj *D_800B4E84;
extern void *D_800B4E80;
extern void *D_800B4E88;
extern void *D_800B4E8C;
extern void *D_800B4E90;
extern u8 D_800E9D20[];
extern u8 D_80141128[];
extern u8 D_8014085C[];
extern u8 D_801431B0[];
extern u8 D_801428E4[];
extern u8 D_80143F38[];
extern u8 D_801433F0[];
extern u8 D_801423AC[];
extern u8 D_8014186C[];
extern u8 D_8014163C[];
extern u8 D_80140AFC[];

extern Obj *func_8008C298(s32);
extern void func_80015AE0(void *, void *);
extern void func_80015D30(void *, void *);

void func_8009B4AC(void *arg0x, s32 arg1) {
    UnkHeader *arg0 = arg0x;
    Obj *o;

    o = func_8008C298(0xAC);
    D_800B4E84 = o;
    func_80015AE0(o, (u32 *)arg0 + arg0->unk4);
    o->unk62 = 0;
    o->unk60 = 0;
    o->unk64 = 0x1000;
    o->unk6C = 0;
    o->unk68 = 0;
    o->unk6A = 0x1000;
    o->unk18 = (u32 *)arg0 + (arg0->unk8 + 1);
    o->unk14 = D_800E9D20;
    o->unk8F = 0;
    switch (D_800EC410.unk812C) {
    case 21:
        D_800B4E90 = D_80141128;
        D_800B4E88 = D_8014085C;
        break;
    case 22:
        D_800B4E90 = D_801431B0;
        D_800B4E88 = D_801428E4;
        D_800B4E8C = D_80143F38;
        D_800B4E80 = D_801433F0;
        break;
    case 4:
    case 33:
        D_800B4E8C = D_801423AC;
        D_800B4E80 = D_8014186C;
        break;
    case 12:
        D_800B4E8C = D_8014163C;
        D_800B4E80 = D_80140AFC;
        break;
    }
    if (arg1 == 1) {
        func_80015D30(o->unk90, (u32 *)arg0 + arg0->unkC);
        o->unk8E = 6;
    }
}
