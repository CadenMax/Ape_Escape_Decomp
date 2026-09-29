#include "ctx.h"

typedef struct Scr {
    u8 pad0[0x28];
    MATRIX m;
    u8 pad48[0x1E];
    u16 unk66;
    u8 pad68[0x10];
    s16 unk78;
    u8 pad7A[2];
    u16 unk7C;
} Scr;

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 pad1E;
    s16 unk20;
    s16 pad22;
    s16 unk24;
    s16 unk26;
    u8 pad28[4];
    u32 unk2C;
} Obj;

typedef struct Fx {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s32 unk8;
    Obj *unkC;
    Obj *unk10;
    Obj *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 pad1E;
    s16 unk20;
    s16 unk22;
} Fx;

typedef struct Game {
    s32 unk0;
    u8 pad4[0x80FC];
    s32 unk8100;
    u8 pad8104[0x56];
    u16 unk815A;
} Game;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0xF0];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Player;

typedef struct Cam {
    u8 pad0[0x182];
    u16 unk182;
    u8 pad184[0x18];
    s16 unk19C;
    u8 pad19E[2];
    s16 unk1A0;
    u8 pad1A2[0x12];
    u16 unk1B4;
    u8 pad1B6[6];
    u16 unk1BC;
} Cam;

typedef struct Mdl {
    u8 pad0[4];
    u16 unk4;
} Mdl;

extern Game D_800EC410;
extern s16 D_800EC388;
extern Cam D_800E53E0;
extern Fx D_800F51E0_gadgets;
extern s32 D_800F51E8;
extern Mdl *D_800EC160;
extern MATRIX D_800F47F0[];
extern u16 D_800EC2FE_playerState;
extern Player D_800EC2A0_player;

extern void func_80098EAC(void);
extern void Sound_StopSE_80088144(s32, s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern s32 func_8007CAA8(s32);
extern s16 func_800879B8(s32, s32);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8007CD6C(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Player_SetState_80064268(s32);
extern void func_80087C7C(s32, s32, s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern Obj *func_80072280(void);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Collision_Set_80071EA4(s32, Obj *, Player *);

static inline Obj *spawn(s32 ang) {
    Obj *o;
    s32 sn;
    s32 cs;
    s32 m;

    o = func_80072280();
    if (o != 0) {
        sn = func_8002FB70(ang);
        cs = func_8002FC40(ang);
        m = D_800F51E0_gadgets.unk8;
        o->unk18 = cs;
        o->unk1A = 0;
        o->unk1C = sn;
        o->unk0 = D_800EC2A0_player.unk24 + ((cs * m) >> 14);
        o->unk4 = D_800EC2A0_player.unk28 - 0x80;
        o->unk8 = D_800EC2A0_player.unk2C + ((sn * m) >> 14);
        o->unk20 = 0x80;
        o->unk24 = 0x12;
        o->unk26 = 0x201;
        Collision_Set_80071EA4(6, o, &D_800EC2A0_player);
    }
    return o;
}

void func_800987C0(void) {
    SVECTOR v;
    Scr *sc;
    Fx *f;
    Player *p;
    Obj *o;
    s32 d;
    s32 a;
    s32 s;
    s32 c;
    s32 flag;
    u16 st;
    Fx *g;
    s32 e;
    s32 ang;
    s32 sn;
    s32 cs;
    s32 m;

    sc = (Scr *)0x1F800000;
    if (D_800EC410.unk8100 & 1) {
        func_80098EAC();
        return;
    }
    if (D_800EC410.unk815A == 0xB || D_800EC388 == 0) {
        sc->unk66 = 0;
        sc->unk7C = 0;
        sc->unk78 = 0;
    } else {
        sc->unk66 = D_800E53E0.unk182;
        sc->unk78 = D_800E53E0.unk1B4;
        sc->unk7C = D_800E53E0.unk1BC;
    }
    f = &D_800F51E0_gadgets;
    switch (f->unk4) {
    default:
    case 0:
        if (f->unk20 != -1) {
            Sound_StopSE_80088144(0x2C, f->unk20);
            f->unk20 = -1;
        }
        if (f->unk22 != -1) {
            Sound_StopSE_80088144(0x2D, f->unk22);
            f->unk22 = -1;
        }
        Matrix_Identity_8004639C(&sc->m);
        f->unk6 = 0;
        if (func_8007CAA8(4)) {
            f->unk18 = (D_800E53E0.unk19C * sc->unk66) >> 13;
            sc->m.t[0] = f->unk18;
            f->unk1C = (D_800E53E0.unk1A0 * sc->unk66) >> 13;
            sc->m.t[2] = f->unk1C;
            d = f->unk8;
            a = abs(sc->unk78);
            if (d > 0x140) {
                f->unk4 = 1;
                f->unk6 = 1;
                if (f->unk20 == -1) {
                    f->unk20 = func_800879B8(0, 0x2C);
                }
            }
            d = d + a - 8;
            if (d < 0) {
                d = 0;
            }
            D_800F51E8 = d;
        } else {
            f->unk18 = 0;
            f->unk1C = 0;
        }
        D_800F51E0_gadgets.unk1A = 0;
        func_8002FF70(&sc->m, &D_800F47F0[D_800EC160->unk4], &sc->m);
        switch (D_800EC2FE_playerState) {
        case 0x31:
        case 0x32:
        case 0x33:
            func_8007CD6C(0);
            break;
        default:
            func_8007CD6C(1);
            func_80098EAC();
            break;
        }
        break;
    case 1:
        if (D_800EC2FE_playerState == 0x8D && f->unk22 == -1) {
            f->unk22 = func_800879B8(0, 0x2D);
        }
        p = &D_800EC2A0_player;
        v.vx = p->unk24;
        v.vy = p->unk28;
        v.vz = p->unk2C;
        Effect_Spawn_80069918(9, &v);
        flag = 0;
        o = D_800F51E0_gadgets.unkC;
        if (o != 0 && (o->unk2C >> 28)) {
            flag = 1;
            do { p->unk120 -= o->unk18 << 5; } while (0);
            { s32 u = D_800F51E0_gadgets.unk8; s32 t = o->unk1C; D_800F51E0_gadgets.unk8 = u - 0x3C; p->unk128 -= t << 5; }
        }
        o = D_800F51E0_gadgets.unk10;
        if (o != 0 && (o->unk2C >> 28)) {
            flag = 1;
            do { D_800EC2A0_player.unk120 -= o->unk18 << 5; } while (0);
            { s32 u = D_800F51E0_gadgets.unk8; s32 t = o->unk1C; D_800F51E0_gadgets.unk8 = u - 0x3C; D_800EC2A0_player.unk128 -= t << 5; }
        }
        o = D_800F51E0_gadgets.unk14;
        if (o != 0 && (o->unk2C >> 28)) {
            flag = 1;
            do { D_800EC2A0_player.unk120 -= o->unk18 << 5; } while (0);
            { s32 u = D_800F51E0_gadgets.unk8; s32 t = o->unk1C; D_800F51E0_gadgets.unk8 = u - 0x3C; D_800EC2A0_player.unk128 -= t << 5; }
        }
        if (flag) {
            D_800EC2A0_player.unk124 += -0x8000;
            Player_SetState_80064268(0x24);
        }
        switch (D_800EC2FE_playerState) {
        case 0x31:
        case 0x32:
        case 0x33:
            func_8007CD6C(0);
            D_800F51E8 = 0;
            break;
        default:
            func_8007CD6C(1);
            func_80098EAC();
            break;
        }
        e = D_800F51E0_gadgets.unk8;
        e -= 3;
        if (e < 0) {
            D_800F51E0_gadgets.unk4 = 0;
        } else {
            if (D_800F51E0_gadgets.unk20 != -1) {
                func_80087C7C(0x2C, D_800F51E0_gadgets.unk20, e * 8 + 0x200, 0x1000);
            }
            cs = (e << 8) / 320;
            if (cs > 0x78) {
                cs = 0x78;
            }
            Pad_Vibrate_8001418C(1, cs, 2);
        }
        g = &D_800F51E0_gadgets;
        g->unk8 = e;
        ang = D_800EC410.unk0 << 8;
        g->unkC = spawn(ang);
        ang += 0x514;
        g->unk10 = spawn(ang);
        ang += 0x514;
        g->unk14 = spawn(ang);
        break;
    }
}
