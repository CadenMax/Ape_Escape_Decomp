#include "ctx.h"

typedef struct Item {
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
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20[6];
} Item;

typedef struct Node {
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
} Node;

typedef struct Unk4E24 {
    s32 *unk0;
    s16 unk4[0xA];
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
} Unk4E24;

typedef struct UnkEC410 {
    u8 unk0[0x812E];
    u16 unk812E;
    u8 unk8130[0x8214 - 0x8130];
    Item *items;
} UnkEC410;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x44 - 0x3C];
    s16 unk44;
    u8 pad46[0x58 - 0x46];
    s16 unk58;
    u8 pad5A[0x60 - 0x5A];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Cam;

extern UnkEC410 D_800EC410;
extern Unk4E24 *D_800B4E24;
extern Cam D_800EC2A0_player;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80066F94(void);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_80066F4C(SVECTOR *, s32);
extern s32 func_8002FB70(s32);
extern void func_800147F0(SVECTOR *, s32);

s32 func_80093A6C(Node *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    Item *item;
    Cam *c;
    Cam *c2;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;
    u16 lvl;

    item = &D_800EC410.items[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        c = &D_800EC2A0_player;
        if (c->unk58 == arg0->unk4) {
            if (arg0->unkC > 0) {
                arg0->unk2 = 3;
            } else {
                arg0->unk2 = 1;
            }
            arg0->unk8 = 0x300;
            arg0->unkA = 0;
            Pad_Vibrate_8001418C(0, 1, 5);
            lvl = D_800EC410.unk812E;
            if (lvl == 7) {
                Sound_PlaySE_800878D0(0xB5);
            } else if (lvl == 0x51 || lvl == 0x52 || lvl == 0x54) {
                Sound_PlaySE_800878D0(0xB3);
            } else if (lvl == 0x32) {
                Sound_PlaySE_800878D0(0xB6);
            } else if (lvl == 0x47) {
                Sound_PlaySE_800878D0(0xAE);
            }
            func_80066F94();
            break;
        }
        if (arg0->unk12 > 0) {
            break;
        }
        dx = item->unk0 - c->unk24;
        dz = item->unk4 - c->unk2C;
        r = item->unk6 + c->unk44 + 0x20;
        if (dx * dx + dz * dz > r * r) {
            break;
        }
        y = item->unk2;
        if (y < c->unk28) {
            break;
        }
        if (c->unk28 < y - item->unk8) {
            break;
        }
        if (arg0->unkC > 0) {
            arg0->unk2 = 3;
        } else {
            arg0->unk2 = 2;
        }
        if (D_800EC410.unk812E == 0x19) {
            Sound_PlaySE_800878D0(0xBB);
        }
        arg0->unk8 = 0x300;
        arg0->unkA = 0;
        Pad_Vibrate_8001418C(0, 1, 5);
        c2 = &D_800EC2A0_player;
        sp10.vx = c2->unk24 + c2->unk30 - item->unk0;
        sp10.vy = 0;
        sp10.vz = c2->unk2C + c2->unk38 - item->unk4;
        func_80030200(&sp10, &sp10);
        sp18.vx = c2->unk30;
        sp18.vy = 0;
        sp18.vz = c2->unk38;
        func_80030200(&sp18, &sp18);
        sp18.vx += sp10.vx;
        sp18.vy = 0;
        sp18.vz += sp10.vz;
        func_80030200(&sp18, &sp18);
        c2->unk60 = sp18.vx;
        c2->unk64 = sp18.vz;
        func_80066F4C(&sp18, 0x1E);
        break;
    case 1:
        sp10.vx = 0x1000;
        sp10.vy = 0x1000;
        sp10.vz = 0x1000;
        if (arg0->unk8 < 0x80) {
            arg0->unk2 = 0;
            goto check;
        }
        sp10.vy = 0x1000 - arg0->unk8 * func_8002FB70(arg0->unkA) / 4096;
        goto step;
    case 2:
        sp10.vx = 0x1000;
        sp10.vy = 0x1000;
        sp10.vz = 0x1000;
        if (arg0->unk8 < 0x80) {
            arg0->unk2 = 0;
            goto check;
        }
        sp10.vx = 0x1000 - arg0->unk8 * func_8002FB70(arg0->unkA) / 4096;
        sp10.vz = 0x1000 - arg0->unk8 * func_8002FB70(arg0->unkA) / 4096;
    step:
        arg0->unkA += 0x100;
        if (arg0->unkA > 0x1000) {
            arg0->unkA = 0;
            arg0->unk8 /= 2;
        }
    check:
        if ((*D_800B4E24[item->unkE].unk0 & 0xF) == 3) {
            func_800147F0(&sp10, D_800B4E24[item->unkE].unk1C);
        }
        break;
    case 3:
        arg0->unkA += arg0->unkE;
        if (arg0->unkA >= arg0->unk10 << 12) {
            arg0->unkA = 0;
            arg0->unk2 = 0;
        }
        D_800B4E24[item->unkE].unk18 = arg0->unkA;
        break;
    }
    return 0;
}
