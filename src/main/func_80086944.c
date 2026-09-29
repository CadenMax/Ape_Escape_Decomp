#include "ctx.h"

typedef struct {
    s32 vx, vy, vz;
} Vec3;

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    SVECTOR unk4;
    u8 padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    Vec3 *unk18;
} Unk800BF430;

typedef struct {
    u8 pad[0x24];
    Vec3 unk24;
    u8 pad30[0x250 - 0x30];
} Unk800E55C0;

typedef struct {
    u8 pad[0x100];
    s32 unk100;
    u8 pad104[0x138 - 0x104];
    u16 unk138;
    s16 unk13A;
} Unk800F4410;

typedef struct {
    u8 pad[0x8134];
    u8 unk8134;
    u8 pad8135[0x8260 - 0x8135];
    SVECTOR unk8260;
} Unk800EC410;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC2A0;

extern Unk800BF430 D_800BF430[];
extern Unk800E55C0 D_800E55C0_monkeys[];
extern Unk800F4410 D_800F4410;
extern Unk800EC410 D_800EC410;
extern Unk800EC2A0 D_800EC2A0_player;
extern SVECTOR D_800BF748;
extern u8 D_800E69C8;
extern s32 func_80087D64(SVECTOR *, s16, s16 *);
extern s32 func_80087FB8(Unk800BF430 *, s16 *);
extern s16 func_800879B8(s32, s16);
extern void Sound_StopSE_80088144(s16, s16);
extern void func_800A3650(s16, s16, s16);
extern void func_8008772C(void);

s32 func_80086944(void) {
    s16 sp10[2];
    SVECTOR sp18;
    Unk800BF430 *e;
    s16 i;
    s16 type;
    s32 r;
    s32 k;
    s16 one;
    s16 neg;
    SVECTOR *pv;

    if (D_800EC410.unk8134 == 0x18 || D_800E69C8 == 1) {
        D_800BF748 = D_800EC410.unk8260;
    } else {
        D_800BF748.vx = D_800EC2A0_player.unk24;
        D_800BF748.vy = D_800EC2A0_player.unk28;
        D_800BF748.vz = D_800EC2A0_player.unk2C;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_800BF430[i];
        pv = &D_800BF430[i].unk4;
        neg = -1;
        one = 1;
        if (e->unk0 < 0) {
            continue;
        }
        type = e->unk0 & 0xF000;
        if (type == 0x2000) {
            r = func_80087D64(&D_800BF430[i].unk4, e->unk10, sp10);
            if (r == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = func_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x3000 || type == 0x4000) {
            r = func_80087FB8(e, sp10);
            if (r == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = func_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x5000) {
            continue;
        } else if (type == 0x6000) {
            if (D_800F4410.unk100 & 2) {
                goto zero;
            }
            sp18.vx = D_800E55C0_monkeys[e->unk10].unk24.vx;
            sp18.vy = D_800E55C0_monkeys[e->unk10].unk24.vy;
            sp18.vz = D_800E55C0_monkeys[e->unk10].unk24.vz;
            func_80087D64(&sp18, 0x2000, sp10);
            goto play;
        } else if (type == 0x7000) {
            if (D_800F4410.unk100 & 4) {
            zero:
                sp10[1] = 0;
                sp10[0] = 0;
                goto play;
            }
            sp18.vx = e->unk18->vx;
            sp18.vy = e->unk18->vy;
            sp18.vz = e->unk18->vz;
            if (func_80087D64(&sp18, e->unk10, sp10) == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = func_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x1000) {
            if (D_800F4410.unk138 == 0) {
                continue;
            }
            sp10[0] = 0x1000;
            sp10[1] = 0x1000;
        } else {
            continue;
        }
    play:
        if (D_800F4410.unk138 - 1 < 4U) {
            k = 0x30 - D_800F4410.unk13A;
            sp10[0] = k * sp10[0] / 48;
            sp10[1] = k * sp10[1] / 48;
        }
        func_800A3650(D_800BF430[i].unk2, sp10[0], sp10[1]);
    }
    func_8008772C();
    return 0;
}
