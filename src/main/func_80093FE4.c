#include "ctx.h"
#define ABS(x) (((x) < 0) ? -(x) : (x))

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
} Node;

typedef struct Unk4E24 {
    s32 *unk0;
    s16 unk4[0xA];
    s16 unk18;
    s16 unk1A[3];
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
    u8 pad3C[0x60 - 0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Cam;

extern UnkEC410 D_800EC410;
extern Unk4E24 *D_800B4E24;
extern Cam D_800EC2A0_player;

extern s32 func_80094410(Item *, s32 *, s32, s32);
extern s32 func_80077518(s32, s32 *, Item *, void *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80066F4C(SVECTOR *, s32);

s32 func_80093FE4(Node *arg0) {
    SVECTOR sp10;
    u8 sp18[16];
    Item *item;
    s32 d;
    s32 *p;
    s32 e;

    item = &D_800EC410.items[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (func_80094410(item, &D_800EC2A0_player.unk24, arg0->unkC, arg0->unkE) == 0) {
            return 0;
        }
        switch (arg0->unk8) {
        case 0:
        case 2:
            if (D_800EC2A0_player.unk30 == 0 || D_800EC2A0_player.unk38 == 0) {
                D_800EC2A0_player.unk30 = D_800EC2A0_player.unk38 = 1;
            }
            sp10.vy = 0;
            sp10.vx = -D_800EC2A0_player.unk30;
            sp10.vz = D_800EC2A0_player.unk38;
            break;
        case 1:
        case 3:
            if (D_800EC2A0_player.unk30 == 0 || D_800EC2A0_player.unk38 == 0) {
                D_800EC2A0_player.unk30 = D_800EC2A0_player.unk38 = 1;
            }
            sp10.vy = 0;
            sp10.vx = D_800EC2A0_player.unk30;
            sp10.vz = -D_800EC2A0_player.unk38;
            break;
        case 4:
        case 6:
            d = func_80077518(0, &D_800EC2A0_player.unk24, item, sp18);
            if (D_800EC410.unk812E == 0x54 && arg0->unkC < d) {
                return 0;
            }
            if (ABS(d) > arg0->unkC) {
                return 0;
            }
            if (D_800EC2A0_player.unk30 == 0 || D_800EC2A0_player.unk38 == 0) {
                D_800EC2A0_player.unk30 = D_800EC2A0_player.unk38 = 1;
            }
            sp10.vy = 0;
            sp10.vx = -D_800EC2A0_player.unk38;
            sp10.vz = -D_800EC2A0_player.unk30;
            break;
        case 5:
        case 7:
            p = &D_800EC2A0_player.unk24;
            e = func_80077518(0xC00, p, item, sp18);
            if (ABS(e) > arg0->unkC) {
                return 0;
            }
            if (D_800EC2A0_player.unk30 == 0 || D_800EC2A0_player.unk38 == 0) {
                D_800EC2A0_player.unk30 = D_800EC2A0_player.unk38 = 1;
            }
            sp10.vx = D_800EC2A0_player.unk38;
            sp10.vz = D_800EC2A0_player.unk30;
            sp10.vy = 0;
            break;
        }
        D_800EC2A0_player.unk30 = sp10.vx * 5;
        D_800EC2A0_player.unk38 = sp10.vz * 5;
        func_80030200(&sp10, &sp10);
        D_800EC2A0_player.unk60 = sp10.vx;
        D_800EC2A0_player.unk64 = sp10.vz;
        arg0->unk2 = 1;
        if (D_800EC410.unk812E == 0x15) {
            Sound_PlaySE_800878D0(0xB3);
        } else if (D_800EC410.unk812E == 0x54) {
            Sound_PlaySE_800878D0(0xB4);
        }
        func_80066F4C(&sp10, arg0->unkA);
        return 0;
    case 1:
        arg0->unk6 += 2;
        if (arg0->unk6 >= arg0->unkA) {
            arg0->unk2 = 2;
            arg0->unk6 = arg0->unkA - 1;
        }
        break;
    case 2:
        arg0->unk6 -= 2;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 0;
            arg0->unk6 = 0;
        }
        break;
    default:
        return 0;
    }
    if (item->unkE >= 0) {
        D_800B4E24[item->unkE].unk18 = arg0->unk6 * ((arg0->unk10 + 1) << 12) / arg0->unkA;
    }
    return 0;
}
