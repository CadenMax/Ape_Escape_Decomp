#include "ctx.h"

typedef struct Range {
    u16 lo;
    u16 hi;
    s32 pad;
} Range;

typedef struct Scratch {
    u8 pad0[0x48];
    Range *unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[0x80 - 0x5C];
    s32 unk80;
} Scratch;

typedef struct Anim {
    s32 unk0;
    Range *unk4;
    s32 unk8;
    s32 unkC;
} Anim;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x5C - 0x3C];
    u16 unk5C;
    u16 unk5E;
    s16 unk60;
    s16 pad62;
    s16 unk64;
    u8 pad66[0x74 - 0x66];
    SVECTOR unk74;
    u8 pad7C[0xB4 - 0x7C];
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 padBC;
    s16 unkBE;
    u8 padC0[0xF2 - 0xC0];
    s8 unkF2;
    u8 padF3[0x120 - 0xF3];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Player;

typedef struct Game53E0 {
    u8 pad0[0xA2];
    s8 unkA2;
} Game53E0;

extern Player D_800EC2A0_player;
extern Anim D_800F4EA0[];
extern Range *D_800F4EA4;
extern s32 D_800F4EA8;
extern s8 D_800E5483;
extern Game53E0 D_800E53E0;
extern MATRIX D_800AE880;
extern MATRIX D_800AE860;

extern void func_8007B3D4(s32);
extern void Player_SetState_80064268(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80066CF0(void *, void *, s32);

void func_80067D0C(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Player *p;
    s32 t;
    s32 dy;
    s32 v;
    Range *r;

    if (D_800EC2A0_player.unk5E < 0x80) {
        r = D_800F4EA4;
    } else {
        r = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4;
    }
    sc->unk48 = r;
    sc->unk4C = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk8;
    sc->unk50 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unkC;
    t = D_800EC2A0_player.unkB4 - D_800EC2A0_player.unk74.vx / 128;
    if (D_800EC2A0_player.unk24 != t) {
        D_800EC2A0_player.unk24 = (D_800EC2A0_player.unk24 + t) / 2;
    }
    t = D_800EC2A0_player.unkB8 - D_800EC2A0_player.unk74.vz / 128;
    if (D_800EC2A0_player.unk2C != t) {
        D_800EC2A0_player.unk2C = (D_800EC2A0_player.unk2C + t) / 2;
    }
    D_800EC2A0_player.unk5C++;
    if (sc->unk80 == 0) {
        dy = -D_800E5483 / 8;
    } else {
        dy = 0;
    }
    if (dy > 0) {
        dy *= 2;
    }
    D_800EC2A0_player.unk28 += dy;
    switch (D_800EC2A0_player.unk5E) {
    case 0x38:
        break;
    case 0x3B:
    case 0x3C:
        p = &D_800EC2A0_player;
        if (p->unkB6 < p->unk28) {
            func_8007B3D4(0);
            p->unk24 -= p->unk60 / 32;
            p->unk2C -= p->unk64 / 32;
            p->unk120 = -p->unk60 * 16;
            p->unk128 = -p->unk64 * 16;
            Player_SetState_80064268(0);
        } else if (dy <= 0) {
            Player_SetState_80064268(0x39);
        }
        break;
    case 0x39:
        if (dy > 0) {
            Player_SetState_80064268(0x3B);
        } else if (dy < 0) {
            Player_SetState_80064268(0x3A);
        }
        break;
    case 0x3A:
        if (dy > 0) {
            Player_SetState_80064268(0x3B);
            break;
        }
        p = &D_800EC2A0_player;
        if (p->unk28 < p->unkB6 - p->unkBE) {
            if (p->unkBA == 1) {
                func_8007B3D4(0);
                p->unk120 = 0;
                p->unk124 = 0;
                p->unk128 = 0;
                p->unk28 = p->unkB6 - p->unkBE - 0x100;
                Player_SetState_80064268(0xE);
                return;
            }
            p->unk28 = p->unkB6 - p->unkBE;
        }
        if (dy == 0) {
            v = D_800EC2A0_player.unk5C - sc->unk48[D_800EC2A0_player.unk5E].lo;
            if (v == 5 || v == 0xF) {
                Player_SetState_80064268(0x39);
            }
        }
        break;
    default:
        Player_SetState_80064268(0x38);
        break;
    }
    Player_CheckTransitions_80064A38(D_800F4EA8);
    Player_CheckTransitions_80064A38(sc->unk4C);
    if (sc->unk80 == 0) {
        if (D_800E53E0.unkA2 >= 0x79) {
            func_800300D0(&D_800AE880, &D_800EC2A0_player.unk74, &D_800EC2A0_player.unk74);
        }
        if (D_800E53E0.unkA2 < -0x78) {
            func_800300D0(&D_800AE860, &D_800EC2A0_player.unk74, &D_800EC2A0_player.unk74);
        }
    }
    func_80066CF0(&D_800EC2A0_player.unk74, &D_800EC2A0_player.unk60, 0x155);
    p = &D_800EC2A0_player;
    if (p->unk5C < sc->unk48[p->unk5E].lo) {
        p->unk5C = sc->unk48[p->unk5E].hi;
    }
    if (p->unk5C > sc->unk48[p->unk5E].hi) {
        p->unk5C = sc->unk48[p->unk5E].lo;
    }
    if (p->unk28 < p->unkB6 - p->unkBE) {
        p->unk28 = p->unkB6 - p->unkBE;
    }
    if (p->unkB6 < p->unk28) {
        p->unk28 = p->unkB6;
    }
    if ((sc->unk54 & sc->unk58 & 0xA) && D_800EC2A0_player.unk5E != 0x38) {
        Player_SetState_80064268(8);
        D_800EC2A0_player.unk24 -= D_800EC2A0_player.unk60 / 32;
        D_800EC2A0_player.unk2C -= D_800EC2A0_player.unk64 / 32;
        D_800EC2A0_player.unk120 = -D_800EC2A0_player.unk60 * 16;
        D_800EC2A0_player.unk128 = -D_800EC2A0_player.unk64 * 16;
        D_800EC2A0_player.unk124 = 0xFFFE2000;
        func_8007B3D4(0);
        return;
    }
    D_800EC2A0_player.unk30 = 0;
    D_800EC2A0_player.unk34 = 0;
    D_800EC2A0_player.unk38 = 0;
    D_800EC2A0_player.unk120 = 0;
}
