#include "ctx.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    u16 unk12;
    s16 unk14;
    u8 pad16[2];
    u16 unk18;
    u8 pad1A[0x1E];
} Thing;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
} Arg;

typedef struct Node {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Node;

typedef struct Big {
    u8 pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[0x8214 - 0x8130];
    Thing *unk8214;
    u8 pad8218[0x8228 - 0x8218];
    Arg *unk8228;
} Big;

extern Big D_800EC410;
extern Node *D_800B4E24;

extern void func_8008EDDC(Thing *, s16, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Thing *);
extern void func_80090F34(s32, s32, s32, s32);
extern void func_80090310(Arg *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_801414A0(Arg *);

s32 func_8008FD10(s16 idx, Arg *other) {
    Arg *s;
    Thing *e;
    s32 x;
    s32 y;

    if (idx < 0) {
        return 0;
    }
    s = &D_800EC410.unk8228[idx];
    e = &D_800EC410.unk8214[s->unk4];
    switch (s->unk0) {
    case 101:
        switch (s->unk2) {
        case 4:
            if (s->unk8 < 8) {
                s->unk2 = 5;
                e->unk18 |= 0x8000;
                break;
            }
            if (other->unk2 == 0) {
                s->unk2 = 5;
            }
            break;
        case 5:
            if (s->unk8 < 8) {
                e->unk18 |= 0x8000;
                s->unk2 = 2;
                func_8008EDDC(e, s->unk8, 2);
                break;
            }
            if (other->unk2 == 1) {
                s->unk2 = 2;
            }
            break;
        case 2:
            if (s->unk8 < 8) {
                e->unk18 |= 0x8000;
                s->unk2 = 5;
                func_8008EDDC(e, s->unk8, 5);
                break;
            }
            if (other->unk2 == 0) {
                s->unk2 = 5;
            }
            break;
        case 1:
            if (s->unk8 < 8) {
                e->unk18 |= 0x8000;
                s->unk2 = 2;
                break;
            }
            if (other->unk2 == 1) {
                if (e->unkE >= 0) {
                    D_800B4E24[e->unkE].unk16 = 0xFFFF;
                }
                s->unk2 = 2;
            }
            break;
        }
        break;
    case 2:
        if ((u32)(s->unk8 - 0x2E) < 4) {
            Sound_PlaySEAt_80087AF8(0x75, e);
            if (s->unk2 == 2) {
                y = 0;
                x = s->unkE;
                s->unk2 = 0;
                goto call;
            } else if (s->unk2 == 0) {
                x = s->unk12;
                y = 0;
                s->unk2 = 2;
                goto call;
            }
        }
        break;
    case 38:
    case 39:
        if (s->unk2 == 4) {
            s->unk2 = 5;
            e->unk18 |= 0x8000;
        }
        break;
    case 3:
    case 20:
        if (s->unk2 == 0) {
            s->unk2 = 1;
        } else if (s->unk2 == 2) {
            s->unk2 = 3;
        } else {
            break;
        }
        e->unk18 |= 0x8000;
        break;
    case 22:
        if (D_800EC410.unk812C == 6 || D_800EC410.unk812E == 0x65) {
            Sound_PlaySEAt_80087AF8(0xB0, e);
        }
    case 6:
        s->unk2 = 1;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk16 = 0xFFFF;
        }
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        break;
    case 10:
        func_80090310(s);
        break;
    case 5:
        e->unk14 = s->unkA;
        e->unk12 &= 0xF0FF;
        if (s->unkA & 0xE) {
            e->unk12 |= 0x400;
        } else {
            e->unk12 |= 0x500;
        }
        func_8008FD10(s->unkC, s);
        s->unk2 = 2;
        if (D_800EC410.unk812E == 0x10) {
            Sound_PlaySE_800878D0(0xB0);
        }
        break;
    case 25:
        s->unk2 = 1;
        s->unkE = e->unk0;
        s->unk10 = e->unk2;
        s->unk12 = e->unk4;
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        break;
    case 44:
        s->unk2 = 2;
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        break;
    case 26:
    case 29:
        if (other->unk2 == 0) {
            s->unk2 = 1;
        } else {
            s->unk2 = 2;
        }
        if (D_800EC410.unk812E == 0x15) {
            Sound_PlaySEAt_80087AF8(0x9B, e);
        }
        break;
    case 36:
        if (other->unk2 == 0 && s->unk2 == 0) {
            s->unk2 = 1;
        }
        s = &D_800EC410.unk8228[idx + 1];
        if (other->unk2 == 0 && s->unk2 == 0) {
            s->unk2 = 1;
        }
        break;
    case 31:
        if (other->unk2 == 0 && s->unk2 == 0) {
            s->unk2 = 1;
        }
        break;
    case 40:
        if (other->unk2 == 0 && s->unk2 == 0) {
            s->unk2 = 1;
            e->unk18 = (e->unk18 & 0xFFF0) | 2;
        }
        break;
    case 7:
        s->unk2 = 1;
        break;
    case 27:
        if ((other->unk2 == 0 && other->unk0 == 2) || other->unk0 == 0x1B) {
            func_8008FD10(s->unkC, s);
            s->unk2 = 1;
        }
        break;
    case 28:
        y = 0;
        if (other->unk2 == 0) {
            x = s->unk10;
        } else {
            x = s->unkE;
        }
    call:
        func_80090F34(e->unkE, x, x, y);
        break;
    case 30:
        { Arg *t = &D_800EC410.unk8228[(s16)s->unk8]; t->unk2 = 5; }
        { Arg *t = &D_800EC410.unk8228[(s16)s->unkA]; t->unk2 = 5; }
        break;
    case 41:
        if (s->unk2 == 0) {
            func_801414A0(s);
        }
        break;
    }
    return 0;
}
