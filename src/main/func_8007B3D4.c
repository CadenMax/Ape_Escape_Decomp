#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x18 - 6];
    u16 unk18;
} Sub70;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x24 - 0x22];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    SVECTOR unk60;
    SVECTOR unk68;
    Sub70 *unk70;
    u8 pad74[0x8E - 0x74];
    s8 unk8E;
    u8 unk8F;
} Ent;


typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x5C - 0x3C];
    s16 unk5C;
    s16 unk5E;
    SVECTOR unk60;
    SVECTOR unk68;
    u8 pad70[4];
    SVECTOR unk74;
    u8 pad7C[0x8C - 0x7C];
    s16 unk8C;
    u8 pad8E[0xB4 - 0x8E];
    s16 unkB4;
    u8 padB6[2];
    s16 unkB8;
    u8 padBA[0xC0 - 0xBA];
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
    SVECTOR unkD0;
    u8 padD8[8];
    s32 unkE0;
    u8 padE4[0xF2 - 0xE4];
    s8 unkF2;
    s8 unkF3;
    u8 padF4[0x100 - 0xF4];
    s16 unk100;
    u8 pad102[0x114 - 0x102];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    u8 pad120[4];
    s32 unk124;
} Cam;

typedef struct {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x812C - 0x8104];
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
    u8 pad8134[0x8158 - 0x8134];
    u16 unk8158;
    u16 unk815A;
} Gfx;

typedef struct {
    u8 pad0[0x20];
    u32 unk20;
} Unk4E70;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[2];
    s32 unk8;
} Unk51E0;

typedef struct {
    u8 pad0[0x80];
    s32 unk80;
    s16 unk84;
} Unk4E30;

typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x46 - 0x33];
    u8 unk46;
} Unk6990;

extern Gfx D_800EC410;
extern Unk4E70 D_800F4E70;
extern Cam D_800EC2A0_player;
extern Unk51E0 D_800F51E0_gadgets;
extern Ent *D_800B4E84;
extern s16 D_800F5234;
extern Unk4E30 *D_800B4E30;
extern Unk6990 D_800E6990_cameraCtl;
extern s32 D_800F4E90;
extern void (*D_800B4E90)(s32);
extern u8 D_800E69D6;
extern s16 D_800EC32C;
extern s16 D_800EC3A0;

extern void func_8004B5B0(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void func_8006BFE4(void);
extern void Player_SetState_80064268(s32);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_80046638(s32, s32, s32);
extern s32 func_800465A4(s32);
extern void func_8004B530(void);
extern void func_80032AFC(s32);
extern void func_80048450(void);
extern void func_8006B450(s16, s16, s16);
extern void Game_Transition_8005D130(s32, s32, s32);
extern s32 Stage_CaptureGoalMet_80097B40(void);
extern void func_80095324(s32);
extern void Mem_Sfree_8008C144(void *);

void func_8007B3D4(s32 arg0) {
    SVECTOR v;
    Cam *c10;
    Cam *c11;
    Cam *c16;
    Cam *c17;
    Cam *c21;
    Cam *c4;
    Cam *c5;
    Cam *c7;
    Cam *c8;
    Cam *c9;
    Ent *e16;
    Ent *e17;
    Ent *e4;
    Ent *e5;
    s32 d1;
    s32 d2;
    s32 t;

    if (arg0 == 0xB || arg0 == 0xE) {
        D_800EC410.unk815A = 0xB;
        D_800F4E70.unk20 &= ~0x10;
        if (arg0 == 0xB) {
            D_800EC410.unk8100 = 0xE;
        }
        D_800EC2A0_player.unk30 = 0;
        D_800EC2A0_player.unk34 = 0;
        D_800EC2A0_player.unk38 = 0;
        if (D_800EC2A0_player.unkF2 == 4 && D_800F51E0_gadgets.unk4 != 0) {
            D_800F51E0_gadgets.unk4 = 0;
            D_800F51E0_gadgets.unk8 = 0;
        }
        return;
    }
    switch (D_800EC410.unk8158) {
    case 0:
    case 5:
    case 6:
        switch (arg0) {
        case 1:
            e4 = D_800B4E84;
            c4 = &D_800EC2A0_player;
            c4->unk24 = e4->unk24;
            c4->unk28 = e4->unk28;
            c4->unk2C = e4->unk2C;
            c4->unk60 = e4->unk60;
            e4->unk70->unk18 |= 0x8000;
            c4->unk30 = 0;
            c4->unk34 = 0;
            c4->unk38 = 0;
            D_800EC410.unk8158 = 1;
            func_8004B5B0(0, 0);
            if (D_800EC410.unk812E != 0x52) {
                Sound_PlaySE_800878D0(0xAC);
            }
            Gadget_Switch_8007ACC4(9, c4->unkF2);
            func_8006BFE4();
            break;
        case 3:
            e5 = D_800B4E84;
            c5 = &D_800EC2A0_player;
            c5->unk24 = e5->unk24;
            c5->unk28 = e5->unk28;
            c5->unk2C = e5->unk2C;
            c5->unk60 = e5->unk60;
            e5->unk70->unk18 |= 0x8000;
            c5->unk30 = 0;
            c5->unk34 = 0;
            c5->unk38 = 0;
            D_800EC410.unk8158 = 3;
            Sound_PlaySE_800878D0(0xAF);
            Gadget_Switch_8007ACC4(9, c5->unkF2);
            break;
        case 8:
            D_800EC410.unk8158 = 8;
            D_800F5234 = 0x26;
            break;
        case 5:
            D_800EC410.unk8158 = arg0;
            Player_SetState_80064268(0x38);
            c7 = &D_800EC2A0_player;
            c7->unk74.vy = 0;
            c7->unk74.vx = c7->unkB4 - c7->unk24;
            c7->unk74.vz = c7->unkB8 - c7->unk2C;
            func_80030200(&c7->unk74, &c7->unk74);
            break;
        case 6:
            D_800EC410.unk8158 = arg0;
            Player_SetState_80064268(0x3D);
            c8 = &D_800EC2A0_player;
            d1 = func_80046638(c8->unk24 - c8->unkC0, 0, c8->unk2C - c8->unkC4);
            d2 = func_80046638(c8->unk24 - c8->unkC6, 0, c8->unk2C - c8->unkCA);
            t = (d2 << 12) / (d1 + d2);
            v.vx = c8->unkC6 - c8->unkC0;
            v.vy = c8->unkC8 - c8->unkC2;
            v.vz = c8->unkCA - c8->unkC4;
            c8->unkCC = t;
            c8->unkCE = func_800465A4(func_80030200(&v, &c8->unkD0));
            break;
        case 10:
            D_800EC410.unk8158 = arg0;
            c9 = &D_800EC2A0_player;
            D_800B4E30->unk84 = c9->unkF2;
            Gadget_Switch_8007ACC4(9, c9->unkF2);
            c9->unk5E = 0x80;
            c9->unk5C = 0;
            if (D_800E6990_cameraCtl.unk46 == 1) {
                func_8004B530();
            }
            if (D_800E6990_cameraCtl.unk32 == 1) {
                D_800E6990_cameraCtl.unk32 = 0;
            }
            func_80032AFC(D_800B4E30->unk80);
            break;
        case 9:
            D_800EC410.unk8158 = arg0;
            Player_SetState_80064268(0x48);
            c10 = &D_800EC2A0_player;
            c10->unk11C = 0;
            c10->unk114 = 0;
            c10->unk38 = 0;
            c10->unk30 = 0;
            D_800F4E90 = 0;
            func_8004B530();
            func_80048450();
            break;
        case 12:
            D_800EC410.unk8158 = arg0;
            c11 = &D_800EC2A0_player;
            c11->unk100 = 0x1E;
            c11->unk28 -= 0x200;
            Player_SetState_80064268(0x24);
            c11->unk8C = 0;
            break;
        case 7:
            D_800EC410.unk8158 = arg0;
            Player_SetState_80064268(0x2E);
            break;
        case 0:
            D_800EC410.unk8158 = arg0;
            D_800EC410.unk815A = 0;
            D_800EC410.unk8100 = 0;
            break;
        case 13:
            D_800EC410.unk8158 = arg0;
            D_800EC3A0 = 0;
            break;
        default:
            D_800EC410.unk8158 = arg0;
            break;
        }
        break;
    case 1:
        D_800EC410.unk8158 = arg0;
        e16 = D_800B4E84;
        if (e16->unk8E <= 0) {
            Sound_PlaySE_800878D0(0x79);
            func_8006B450(e16->unk1C, e16->unk1E, e16->unk20);
            D_800B4E90(1);
        } else {
            e16->unk70->unk18 &= 0x7FFF;
            e16->unk70->unk0 = D_800EC2A0_player.unk24;
            e16->unk70->unk2 = D_800EC2A0_player.unk28;
            e16->unk70->unk4 = D_800EC2A0_player.unk2C;
            e16->unk60 = D_800EC2A0_player.unk60;
            e16->unk68 = D_800EC2A0_player.unk68;
        }
        e16->unk8F = 10;
        Player_SetState_80064268(8);
        c16 = &D_800EC2A0_player;
        c16->unk34 = -0x1E;
        c16->unk124 = 0xFFFE2000;
        c16->unk118 = 0xFFFE2000;
        c16->unkE0 = 0;
        c16->unk28 -= 0xA2;
        if (D_800E69D6 == 1) {
            func_8004B530();
        }
        Gadget_Switch_8007ACC4(c16->unkF3, c16->unkF2);
        break;
    case 3:
        D_800EC410.unk8158 = arg0;
        Player_SetState_80064268(8);
        e17 = D_800B4E84;
        c17 = &D_800EC2A0_player;
        e17->unk70->unk0 = c17->unk24;
        e17->unk70->unk2 = c17->unk28 + 0x80;
        e17->unk70->unk4 = c17->unk2C;
        e17->unk60 = c17->unk60;
        e17->unk70->unk18 &= 0x7FFF;
        e17->unk8F = 10;
        c17->unk34 = -0x1E;
        c17->unk124 = 0xFFFE2000;
        c17->unk118 = 0xFFFE2000;
        c17->unkE0 = 0;
        c17->unk28 -= 2;
        c17->unk60.vx = -c17->unk60.vx;
        c17->unk60.vz = -c17->unk60.vz;
        Gadget_Switch_8007ACC4(c17->unkF3, c17->unkF2);
        break;
    case 8:
        switch (arg0) {
        case 0:
        default:
            D_800EC410.unk8100 = 0;
            if (D_800EC410.unk812C == 0x20) {
                Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
                D_800EC410.unk8158 = arg0;
            } else if (Stage_CaptureGoalMet_80097B40() != 0) {
                Game_Transition_8005D130(0x12, D_800EC410.unk812E, D_800EC410.unk8132);
            } else {
                Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
                func_80095324(0);
                D_800EC410.unk8158 = arg0;
            }
            break;
        case 9:
            D_800EC410.unk8158 = arg0;
            Player_SetState_80064268(0x48);
            c21 = &D_800EC2A0_player;
            c21->unk11C = 0;
            c21->unk114 = 0;
            c21->unk38 = 0;
            c21->unk30 = 0;
            D_800F4E90 = 0;
            break;
        }
        break;
    case 10:
        D_800EC410.unk8158 = arg0;
        Gadget_Switch_8007ACC4(D_800B4E30->unk84, -1);
        Mem_Sfree_8008C144((void *)D_800B4E30->unk80);
        Mem_Sfree_8008C144(D_800B4E30);
        func_80032AFC(0);
        Player_SetState_80064268(0);
        D_800EC32C = 0;
        break;
    default:
        if (arg0 == 0xD) {
            D_800EC410.unk8158 = arg0;
            D_800EC3A0 = 0;
        } else {
            D_800EC410.unk8158 = arg0;
        }
        break;
    }
}
