#include "ctx.h"

typedef struct Thing {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[8];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x32 - 0x1A];
    s16 unk32;
    u8 pad34[4];
} Thing;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Arg;

typedef struct Tbl {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Tbl;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

extern Big D_800EC410;
extern s16 D_800EC2F8;
extern Tbl *D_800B4E24;

extern s32 func_80094F3C(Thing *);
extern void Sound_PlaySEAt_80087AF8(s32, Thing *);
extern s32 func_80094A9C(s16, s16);
extern s32 func_80094C4C(s16, Thing *, s16 *);
extern s32 func_80094B28(s32);

s32 func_800944C0(Arg *a) {
    Thing *e;

    e = &D_800EC410.unk8214[a->unk4];
    switch (a->unk2) {
    case 0:
        if (D_800EC2F8 == a->unk4 || func_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->unk18 = (e->unk18 & 0xFFF0) | 2;
                a->unk6 = 1;
                a->unk2 = 1;
                a->unk12 = e->unk0;
                a->unk14 = e->unk2;
                a->unk16 = e->unk4;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                if (a->unkA >= 0) {
                    func_80094A9C(a->unkA, 1);
                }
                break;
            }
        }
        if (D_800EC2F8 < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case 1:
        if (a->unk10 >= 0) {
            func_80094C4C(a->unk10, e, &a->unk12);
        }
        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }
        e->unk18 = (e->unk18 & 0xFFF0) | 1;
        a->unk2 = 2;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->unk6 = D_800EC2F8 == a->unk4;
        break;
    case 2:
        if (D_800EC2F8 == a->unk4 || func_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->unk18 = (e->unk18 & 0xFFF0) | 2;
                a->unk2 = 3;
                a->unk6 = 1;
                a->unk12 = e->unk0;
                a->unk14 = e->unk2;
                a->unk16 = e->unk4;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                if (a->unkA >= 0) {
                    func_80094A9C(a->unkA, 3);
                }
                break;
            }
        }
        if (D_800EC2F8 < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case 3:
        if (a->unk10 >= 0) {
            func_80094C4C(a->unk10, e, &a->unk12);
        }
        if (e->unk32 != 1) {
            break;
        }
        e->unk18 = (e->unk18 & 0xFFF0) | 1;
        a->unk2 = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->unk6 = D_800EC2F8 == a->unk4;
        break;
    }
    return 0;
}

s32 func_8009476C(Arg *a) {
    Thing *e;
    s32 r;

    e = &D_800EC410.unk8214[a->unk4];
    switch (a->unk2) {
    case 0:
        r = func_80094B28(a->unkA);
        if (a->unk6 == 0) {
            if (D_800EC2F8 == a->unk4 || func_80094F3C(e) != 0 || r != 0) {
                e->unk18 = (e->unk18 & 0xFFF0) | 2;
                a->unk6 = 1;
                a->unk2 = 1;
                a->unkE = e->unk0;
                a->unk10 = e->unk2;
                a->unk12 = e->unk4;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                break;
            }
        }
        if (D_800EC2F8 != a->unk4 && r == 0) {
            a->unk6 = 0;
        }
        break;
    case 1:
        func_80094C4C(a->unkA, e, &a->unkE);
        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }
        e->unk18 = (e->unk18 & 0xFFF0) | 1;
        a->unk2 = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        if (a->unkA >= 0) {
            r = func_80094B28(a->unkA);
        }
        if (D_800EC2F8 != a->unk4 && r == 0) {
            a->unk6 = 0;
        } else {
            a->unk6 = 1;
        }
        break;
    }
    return 0;
}

s32 func_80094930(Arg *a) {
    Thing *e;

    e = &D_800EC410.unk8214[a->unk4];
    e->unk18 = (e->unk18 & 0xFFF0) | 1;
    a->unk6 = 0;
    a->unk2 = a->unk14;
    if (a->unk8 == 0 && e->unkE >= 0) {
        D_800B4E24[e->unkE].unk16 = 0;
    }
    if (a->unk14 == 1) {
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk16 = 0xFFFF;
        }
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
    }
    return 0;
}

s32 func_800949F8(Arg *a) {
    Thing *e;

    e = &D_800EC410.unk8214[a->unk4];
    if (a->unk2 == 1) {
        func_80094C4C(a->unkA, e, &a->unkE);
        if (e->unk32 >= a->unkC * 2) {
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
            a->unk2 = 2;
        }
    }
    return 0;
}
