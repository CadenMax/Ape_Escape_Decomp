#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct {
    u8 pad0[0x28];
    s32 y;
    u8 pad2C[0x18];
    s16 unk44;
    u8 pad46[0x16];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    Anim *unk88;
    u8 pad8C[3];
    u8 unk8F;
    u8 pad90[0xA];
    s16 unk9A;
    u8 pad9C[2];
    s16 unk9E;
    u8 padA0[8];
    s16 unkA8;
    u8 padAA[8];
    s16 unkB2;
    u8 padB4[0x2C];
    u32 flags;
} Actor;

extern u16 D_800AE9D0;

extern void func_80053E1C(Actor *);
extern void func_80058154(Actor *, s32);
extern s32 func_80053C34(Actor *);
extern s32 func_80055738(Actor *, s32, s32, s32, s32);
extern void func_80055480(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_80053D08(Actor *, s32);
extern void func_80053CD4(Actor *);
extern void func_80057524(Actor *, s32, s32, s32, s32);
extern void func_80053A8C(Actor *);
extern void func_80053B64(Actor *, s32);
extern void func_80053A3C(Actor *, s32);
extern void func_800539D4(Actor *);
extern void func_800570F4(Actor *, s32);
extern s32 func_80055390(Actor *, s32);
extern void func_80053E04(Actor *);
extern s16 func_80056364(Actor *, s32);
extern void func_80053AE0(Actor *);
extern void func_80053BF8(Actor *);

void func_80053EB8(Actor *o) {
    u16 r;
    u16 t;

    if (!((o->flags >> 3) & 1)) {
        func_80053E1C(o);
        o->flags |= 8;
    }
    func_80058154(o, o->unk44);
    if (func_80053C34(o) != 0)
        return;
    switch (o->unk80) {
    case 1:
        if (func_80055738(o, o->unk9A, (s16)o->y, o->unk9E, 8) != 0) {
            o->unk80 = 9;
            o->unk7F = 3;
            o->unk5C = o->unk88[o->unk7F].unk0;
            o->flags &= ~0x1000;
        }
        func_80055480(o);
        break;
    case 9:
        if (o->unk7F == 3) {
            if (o->unk5C < o->unk88[o->unk7F].unk2)
                break;
            o->unk7F = 4;
            t = o->unk88[o->unk7F].unk0;
            o->unk8F = 0;
            o->unk5C = t;
            r = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = r;
            Obj_Countdown_800558AC(o, r >> 8);
            break;
        }
        if (func_80053D08(o, 1) != 0)
            break;
        if (o->unk8F == 0) {
            o->unk5C = o->unk88[o->unk7F].unk0;
        } else if (o->unk5C == o->unk88[o->unk7F].unk2) {
            o->unk8F = 0;
            r = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = r;
            Obj_Countdown_800558AC(o, r >> 8);
        }
        if (Obj_Countdown_800558AC(o, -1) == 0)
            o->unk8F = 1;
        break;
    case 2:
        if (o->unk5C >= o->unk88[o->unk7F].unk2)
            func_80053CD4(o);
        break;
    case 3:
        func_80057524(o, 4, 0, 0, 0);
        func_80053A8C(o);
        func_80053B64(o, o->unkA8 >> 3);
        func_80053A3C(o, 1);
        func_800539D4(o);
        func_800570F4(o, o->unk88[o->unk7F].unk2);
        if (func_80055390(o, 0x32) != 0)
            func_80053E04(o);
        else if (func_80056364(o, 0x40) == 0)
            o->unkA8 *= -1;
        func_80053AE0(o);
        break;
    case 8:
        func_80053A3C(o, 0);
        if (o->unkB2 == 0) {
            o->unk80 = 6;
            o->unk7F = 2;
            o->unk5C = o->unk88[2].unk2 - 2;
        }
        break;
    case 6:
        o->unk5C -= 2;
        if (o->unk88[o->unk7F].unk0 >= o->unk5C)
            func_80053BF8(o);
        break;
    }
}
