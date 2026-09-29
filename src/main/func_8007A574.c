#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct Obj {
    u8 pad0[0x2C];
    u32 unk2C;
} Obj;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u16 unk5E;
    Vec8 unk60;
} Player;

typedef struct Cam {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 pad12;
    Obj *unk14;
    Obj *unk18;
} Cam;

typedef struct Game53E0 {
    u8 pad0[0x17A];
    u16 unk17A;
    u8 pad17C[0x182 - 0x17C];
    volatile u16 unk182;
    u8 pad184[0x1AC - 0x184];
    s16 unk1AC;
} Game53E0;

typedef struct Scratch {
    u8 pad0[0x28];
    MATRIX m;
    s32 unk48;
} Scratch;

extern SVECTOR D_800A5FD0;
extern Cam D_800F51E0_gadgets;
extern s16 D_800F51E6;
extern Player D_800EC2A0_player;
extern Game53E0 D_800E53E0;
extern u16 D_800E555A;
extern u16 D_800E5562;
extern u16 D_800EC2FE_playerState;
extern s32 D_800EC310;
extern s32 D_800F4EF4;
extern MATRIX D_800F4810;

extern void Player_SetState_80064268(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8007CD6C(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8007CB40(MATRIX *, s32, s32);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void func_8007A574(void) {
    u8 unused[0x50];
    SVECTOR sv;
    Scratch *sc = (Scratch *)0x1F800000;
    Cam *p;
    Cam *pa;
    Cam *pb;
    Cam *pc;
    Eff *o;
    MATRIX *m;
    MATRIX *mm;
    s32 st;
    s32 t;
    s32 snd;
    s32 y;

    sv = D_800A5FD0;
    sc->unk48 = D_800F4EF4;
    pa = &D_800F51E0_gadgets;
    st = pa->unk8;
    if (st == 2) {
        pa->unk4 = 0x400;
        if (D_800E555A == 0) {
            pa->unk8 = 0;
        }
        if (D_800EC2FE_playerState == 0x82) {
            Player_SetState_80064268(1);
        }
    } else {
        switch (D_800EC2A0_player.unk5E) {
        case 0x80:
            switch (D_800EC2A0_player.unk5C) {
            case 0:
                if (D_800E53E0.unk182 < 0x79) {
                    pa->unk8 = 0;
                    pa->unk4 = 0x400;
                } else {
                    pa->unk8 = 1;
                    pa->unk4 = D_800E53E0.unk182 << 5;
                }
                break;
            case 0xD:
                if (st != 0) {
                    pa->unk8 = 0;
                    pa->unk4 = (D_800E53E0.unk182 << 3) + 0x400;
                    if (D_800E53E0.unk17A != 0) {
                        D_800EC2A0_player.unk5C--;
                    }
                }
                break;
            }
            break;
        case 0x82:
            pa->unk8 = 0;
            pa->unk4 = (D_800E5562 << 3) + 0x400;
            break;
        case 0x81:
            t = D_800EC2A0_player.unk5C - 0x13;
            if (t == 0) {
                pa->unk8 = 1;
                pa->unk4 = 0x1000;
            } else if (t >= 0xE) {
                pa->unk8 = 0;
                pa->unk4 = 0x400;
            }
            break;
        default:
            D_800F51E0_gadgets.unk4 = 0x400;
            D_800F51E0_gadgets.unk8 = 0;
            D_800F51E0_gadgets.unk14 = 0;
            break;
        }
    }
    pb = &D_800F51E0_gadgets;
    snd = 0;
    if (pb->unk14 != 0) {
        if ((pb->unk14->unk2C >> 28) == 0xA) {
            snd = 0x1C;
            pb->unk4 = 0x400;
            pb->unk8 = 2;
            Pad_Vibrate_8001418C(1, 0xC8, 4);
        }
        pb->unk14 = 0;
    }
    pc = &D_800F51E0_gadgets;
    if (pc->unk18 != 0) {
        if ((pc->unk14->unk2C >> 28) == 0xA) {
            snd = 0x1C;
            pc->unk4 = 0x400;
            pc->unk8 = 2;
            Pad_Vibrate_8001418C(1, 0xC8, 4);
        }
        pc->unk18 = 0;
    }
    if (snd != 0) {
        Sound_PlaySE_800878D0(snd);
    }
    D_800F51E0_gadgets.unk6 = (D_800F51E0_gadgets.unk6 + D_800F51E0_gadgets.unk4) / 2;
    switch (D_800EC2FE_playerState) {
    case 0xE:
    case 0xF:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
        func_8007CD6C(0);
        return;
    }
    func_8007CD6C(1);
    mm = &sc->m;
    if ((D_800EC310 & 0xF0) == 0x80) {
        Matrix_Identity_8004639C(mm);
        sc->m.t[2] = -0x30;
        sc->m.t[1] = 0x20;
        func_8002FF70(&D_800F4810, mm, mm);
        func_8007CB40(mm, D_800F51E6, 1);
    } else {
        func_8007CB40(&D_800F4810, D_800F51E6, 1);
    }
    p = &D_800F51E0_gadgets;
    if (p->unk8 == 1 || (D_800EC2FE_playerState == 0x82 && D_800E53E0.unk182 >= 0x79 && D_800E53E0.unk1AC < 0xE10)) {
        o = func_80072280();
        if (o != 0) {
            o->unk18 = D_800EC2A0_player.unk60;
            o->unk0 = p->unkC;
            y = p->unkE;
            if (D_800EC2A0_player.unk5E == 0x81) {
                y -= 0x40;
            }
            o->unk4 = y;
            t = p->unk10;
            o->unk8 = t;
            o->unk20 = 0x96;
            o->unk24 = 0x836;
            o->unk26 = 0x202;
            p->unk14 = (Obj *)o;
            Collision_Set_80071EA4(0xD, o, &D_800EC2A0_player);
        }
        o = func_80072280();
        if (o != 0) {
            o->unk18 = D_800EC2A0_player.unk60;
            o->unk0 = (D_800EC2A0_player.unk24 + D_800F51E0_gadgets.unkC) >> 1;
            y = D_800F51E0_gadgets.unkE;
            if (D_800EC2A0_player.unk5E == 0x81) {
                y -= 0x40;
            }
            o->unk4 = y;
            o->unk8 = (D_800EC2A0_player.unk2C + D_800F51E0_gadgets.unk10) >> 1;
            o->unk20 = 0x96;
            o->unk24 = 0x836;
            o->unk26 = 0x202;
            D_800F51E0_gadgets.unk18 = (Obj *)o;
            Collision_Set_80071EA4(0xC, o, &D_800EC2A0_player);
        }
    }
}
