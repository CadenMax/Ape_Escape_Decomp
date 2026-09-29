#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimEntry;

typedef struct {
    s32 unk0;
    AnimEntry *unk4;
    s32 unk8;
    s32 unkC;
} AnimSet;

typedef struct {
    u8 pad0[0x48];
    AnimEntry *unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[0x64 - 0x5C];
    u16 unk64;
    u8 pad66[0x80 - 0x66];
    s32 unk80;
} Scratch;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Sub14;

typedef struct {
    u8 pad0[0x14];
    Sub14 *unk14;
    u8 pad18[0x24 - 0x18];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[0x74 - 0x68];
    s32 unk74;
    s32 unk78;
    u8 pad7C[0xC0 - 0x7C];
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
    s16 unkD0;
    s16 unkD2;
    s16 unkD4;
    u8 padD6[0xE0 - 0xD6];
    s32 unkE0;
    u8 padE4[0xF2 - 0xE4];
    s8 unkF2;
    u8 padF3[0x118 - 0xF3];
    s32 unk118;
    u8 pad11C[0x120 - 0x11C];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} StructEC2A0;

typedef struct {
    u8 pad0[0x180];
    u16 unk180;
    u8 pad182[0x194 - 0x182];
    u8 unk194[4];
} Unk53E0;

extern StructEC2A0 D_800EC2A0_player;
extern u16 D_800EC2FE_playerState;
extern AnimSet D_800F4EA0[];
extern AnimEntry *D_800F4EA4;
extern s32 D_800F4EA8;
extern u8 D_800E69D6;
extern Unk53E0 D_800E53E0;
extern u16 D_800E5558;

extern void func_8004B530(void);
extern void func_80066CF0(void *, void *, s32);
extern void Player_SetState_80064268(s32);
extern s32 Player_CheckTransitions_80064A38(s32);
extern void func_8007B3D4(s32);

void func_80068244(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    StructEC2A0 *c;
    StructEC2A0 *d;
    AnimEntry *p;
    s32 t;
    s32 u;
    s32 x;
    s32 s;

    if (D_800EC2A0_player.unk5E < 0x80) {
        p = D_800F4EA4;
    } else {
        p = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4;
    }
    c = &D_800EC2A0_player;
    sp->unk48 = p;
    sp->unk4C = D_800F4EA0[c->unkF2 + 1].unk8;
    sp->unk50 = D_800F4EA0[c->unkF2 + 1].unkC;
    c->unk128 = 0;
    c->unk120 = 0;
    c->unk124 = 0;
    x = (c->unkC0 * (t = c->unkCC) + c->unkC6 * (u = 0x1000 - t)) / 4096;
    if (c->unk24 != x) {
        c->unk24 = (c->unk24 + x) / 2;
    }
    x = (c->unkC2 * t + c->unkC8 * u) / 4096;
    if (c->unk28 != x) {
        c->unk28 = (c->unk28 + x) / 2;
    }
    x = (c->unkC4 * t + c->unkCA * u) / 4096;
    if (c->unk2C != x) {
        c->unk2C = (c->unk2C + x) / 2;
    }
    c->unk5C++;
    if (D_800E69D6 == 1) {
        func_8004B530();
    }
    if (sp->unk80 == 0 && D_800E53E0.unk180 != 0) {
        func_80066CF0(D_800E53E0.unk194, &c->unk60, 0x155);
    }
    s = 0;
    switch (D_800EC2FE_playerState) {
    case 0x3D:
        break;
    case 0x40:
    case 0x41:
        s = D_800EC2A0_player.unk60 * D_800EC2A0_player.unkD0 + D_800EC2A0_player.unk64 * D_800EC2A0_player.unkD4;
        s = s / D_800EC2A0_player.unkCE;
        s = (s * sp->unk64) >> 15;
        break;
    case 0x3F:
        if (sp->unk64 != 0) {
            Player_SetState_80064268(0x41);
        }
        break;
    case 0x3E:
        if (sp->unk64 != 0) {
            Player_SetState_80064268(0x40);
        }
        break;
    default:
        Player_SetState_80064268(0x3D);
        break;
    }
    D_800EC2A0_player.unkCC -= s;
    D_800EC2A0_player.unkCC = (D_800EC2A0_player.unkCC < 0) ? 0 : ((D_800EC2A0_player.unkCC > 0x1000) ? 0x1000 : D_800EC2A0_player.unkCC);
    Player_CheckTransitions_80064A38(D_800F4EA8);
    Player_CheckTransitions_80064A38(sp->unk4C);
    if ((sp->unk54 & sp->unk58 & 0xA) && (d = &D_800EC2A0_player)->unk5E != 0x3D) {
        Player_SetState_80064268(0x35);
        if (D_800E5558 == 0) {
            d->unk120 = 0;
            d->unk128 = 0;
        } else {
            d->unk120 = d->unk60 << 4;
            d->unk128 = d->unk64 << 4;
        }
        D_800EC2A0_player.unk124 = 0xFFFC0000;
        D_800EC2A0_player.unk118 = 0xFFFC0000;
        D_800EC2A0_player.unk74 = *(s32 *)&D_800EC2A0_player.unk60;
        D_800EC2A0_player.unk78 = *(s32 *)&D_800EC2A0_player.unk64;
        func_8007B3D4(0);
    } else {
        d = &D_800EC2A0_player;
        if (!(d->unkE0 & 4)) {
            func_8007B3D4(0);
            Player_SetState_80064268(0x24);
        }
        d->unk14->unk18 = -0x100;
        d->unk14->unk14 = 0;
        d->unk14->unk1C = 0;
    }
}
