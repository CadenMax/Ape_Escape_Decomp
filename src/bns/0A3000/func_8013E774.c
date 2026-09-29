#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    char pad7D[2];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    AnimEntry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xC2 - 0xA2];
    s16 unkC2;
    char padC4[0xCF - 0xC4];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Actor;

extern void func_80051E54(Actor *);
extern void func_80051DEC(Actor *);
extern void func_80052058(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80058154(Actor *, s32);
extern void func_8013E674(Actor *);
extern void func_8013E6F8(Actor *);
extern void func_8013E6B4(Actor *);

void func_8013E774(Actor *arg0) {
    s32 state;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unk44 = 0xFA;
        arg0->unk46 = 0x200;
        arg0->unk7C = -1;
        arg0->unk80 = 1;
        arg0->unkA0 = 0;
        arg0->unk7F = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unk5C = arg0->unk88[0].unk0;
        func_80051E54(arg0);
        func_80052058(arg0, 0x84);
        arg0->unkC2 = 0;
        arg0->unkE0 |= 8;
    }
    if (arg0->unkCF == 1) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88[1].unk0;
        func_80051DEC(arg0);
        func_80052058(arg0, 0x84);
        Obj_PlaySE_80055424(arg0, 0x5C);
    }
    arg0->unkCF = 0;
    func_80058154(arg0, arg0->unk44);
    state = arg0->unk80;
    if (state == 2) {
        goto case2;
    }
    if (state <= 2) {
        goto done;
    }
    if (state == 3) {
        goto case3;
    }
    if (state == 4) {
        goto case4;
    }
    goto done;

case2:
    if ((u16) arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
        arg0->unk80 = 3;
        arg0->unk7F = state;
        arg0->unk5C = arg0->unk88[2].unk0;
        arg0->unkC2 = 0x12C;
        func_8013E674(arg0);
        func_8013E6F8(arg0);
    }
    goto done;

case3:
    if (arg0->unkC2 != 0) {
        arg0->unkC2--;
        goto done;
    }
    arg0->unk80 = 4;
    arg0->unk7F = state;
    arg0->unk5C = arg0->unk88[3].unk0;
    func_8013E6B4(arg0);
    Obj_PlaySE_80055424(arg0, 0x5E);
    goto done;

case4:
    if ((u16) arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        func_80052058(arg0, 0x19);
        func_80051E54(arg0);
    }
done:
    ;
}
