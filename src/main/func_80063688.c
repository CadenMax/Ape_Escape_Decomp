#include "ctx.h"

typedef struct Sub0 {
    u8 pad0[6];
    u16 unk6;
} Sub0;

typedef struct Player {
    Sub0 *unk0;
    u8 pad4[0x14 - 0x4];
    s32 unk14;
    u8 pad18[0x1C - 0x18];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x24 - 0x22];
    u16 unk24;
    u8 pad26[2];
    u16 unk28;
    u8 pad2A[2];
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    u16 unk5C;
    u16 unk5E;
    SVECTOR unk60;
    u8 unk68[0x70 - 0x68];
    s32 unk70;
    u8 pad74[0x80 - 0x74];
    u8 unk80[0x88 - 0x80];
    u16 unk88;
    u16 unk8A;
    u16 unk8C;
    u8 pad8E[2];
    s32 unk90;
    u8 unk94[0xE0 - 0x94];
    s32 unkE0;
    u8 padE4[0xF4 - 0xE4];
    u8 unkF4;
    u8 unkF5;
    u8 unkF6;
    u8 padF7;
    u8 unkF8;
    u8 unkF9;
    u8 unkFA;
    u8 padFB;
    u8 padFC[2];
    s16 unkFE;
    u8 pad100[2];
    s16 unk102;
    s32 unk104;
    u8 pad108[0x12C - 0x108];
    s32 unk12C;
    u8 pad130[0x136 - 0x130];
    s16 unk136;
    u16 unk138;
    u8 pad13A[2];
    u16 unk13C;
} Player;

typedef struct Entry {
    s8 unk0[0x4078];
} Entry;

typedef struct Gfx {
    s8 pad0[0xC];
    s32 unkC;
    s8 pad10[0x70];
    Entry unk80[1];
    u8 pad40F8[0x8158 - 0x40F8];
    u16 unk8158;
    u8 pad815A[0x8284 - 0x815A];
    u32 unk8284;
} Gfx;

typedef struct Game {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x46 - 0x33];
    u8 unk46;
} Game;

typedef struct Pad {
    u8 pad0[0xA2];
    s8 unkA2;
    s8 unkA3;
    u8 padA4[0x158 - 0xA4];
    s32 unk158;
    u8 pad15C[4];
    s32 unk160;
} Pad;

typedef struct St51E0 {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[2];
    s32 unk8;
} St51E0;

typedef struct St5290 {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
} St5290;

typedef struct Mdl {
    u8 pad0[4];
    u16 unk4;
} Mdl;

typedef struct Obj16 {
    Mdl *unk0;
    u8 pad4[0xC];
} Obj16;

typedef struct M32 {
    u8 pad[0x20];
} M32;

typedef struct Scratch {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x3F4 - 0x24];
    u8 unk3F4;
} Scratch;

extern Player D_800EC2A0_player;
extern Gfx D_800EC410;
extern Game D_800E6990_cameraCtl;
extern u8 D_800E69C2;
extern Pad D_800E53E0;
extern SVECTOR D_800F4BF0[];
extern s32 D_800E7980_viewMatrix[];
extern s32 D_800E7DC0[];
extern s8 D_800EC392_heldGadget;
extern St51E0 D_800F51E0_gadgets;
extern St5290 D_800F5290;
extern s16 D_800F4E8E;
extern s16 D_800EC388;
extern s32 D_800F52A0;
extern Obj16 D_800EC1A0;
extern M32 D_800E9F00;
extern Obj16 D_800EC120[];
extern M32 D_800E9D20[];

extern void func_80014FC0(Player *, s32, s32, s32);
extern s32 func_80015260(Player *, s32);
extern void func_8001528C(Player *, s32, s32, s32);
extern void func_80014D90(Player *);
extern void func_80015F44(s32, void *);
extern void func_80014AA4(void *, void *, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern s32 func_8002FB70(s32);
extern void func_80030E80(s32, VECTOR *);
extern void func_80015524(Player *, s32);
extern void Model_ProjectVerts_80016A80(Player *);
extern void func_8002FB20(s32 *);
extern void func_8002FB50(s32 *);
extern void func_8001F454(s32 *, s32, s32);
extern void func_80016BB4(Player *);
extern void func_8001CE74(Entry *, s32 *, Player *);
extern void func_8006E614(SVECTOR *, s32, s32, s32);
extern void func_80015D78(s32, s32, s32, s32);
extern u8 func_800463C4(s32, s32, s32);
extern void Model_Draw_80017CF4(Entry *, s32 *, void *);
extern void Gadget_StopSounds_8007A1E0(s32);
extern s32 func_80068BDC(void);
extern void func_800161E0(void *, void *, s32 *);
extern void func_8007C678(void);
extern void func_8007C72C(void);
extern void func_80068C20(void);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_800987C0(void);
extern void func_8009AE40(void);
extern void func_800990CC(void);
extern void func_8009A8E0(void);
extern void func_80099D24(void);
extern void func_8007A574(void);
extern void func_8009B2A0(void);
extern void func_80099E50(void);
extern void func_8005E030(s32, s32);
extern void func_8001F624(void *, s32, s32, s32);

static inline void squash(Player *p) {
    s32 t;
    VECTOR tmp;
    VECTOR v;
    s32 n;
    func_800A3820(&v, 0, 0x10);
    v.vx = 0x1000;
    t = func_8002FB70(p->unkFE * 300);
    n = p->unkFE;
    v.vz = 0x1000;
    v.vy = 0x1000 - (t * n) / 240;
    v.vy -= (n << 12) / 80;
    tmp = v;
    func_80030E80(p->unk14, &tmp);
}

static inline void shadow(Player *p, Scratch *sc) {
    VECTOR pad; /* unused: places tmp/s1 at sp+0x20/0x28 */
    SVECTOR tmp;
    SVECTOR s1;
    func_80016BB4(p);
    sc->unk3F4 = 2;
    func_8001CE74(&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, p);
    func_800A3820(&s1, 0, 8);
    s1.vx = p->unk24;
    s1.vy = p->unk28 - 0xC0;
    s1.vz = p->unk2C;
    tmp = s1;
    func_8006E614(&tmp, 0x180, 1, 0x404040);
}

void func_80063688(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Player *p;
    Player *q;
    Player *w;
    Player *u;
    s32 sxy;
    Obj16 *e;
    St5290 *r;
    s32 x, y, z;

    if (D_800EC410.unk8158 == 0xC) {
        return;
    }
    p = &D_800EC2A0_player;
    if ((p->unk70 & 0xF0) == 0x20 || p->unk8C == 0xFFFF) {
        p->unk88 = p->unk5C + 1;
        func_80014FC0(p, p->unk5C, p->unk88, p->unk8A);
    } else if (p->unk8C == 0xFFFE) {
        func_80014FC0(p, p->unk5C, p->unk88, p->unk8A);
    } else if (p->unk8C != 0) {
        func_8001528C(p, func_80015260(p, p->unk5C), p->unk90, p->unk8C * 819);
    } else {
        func_80014D90(p);
    }

    if (D_800EC2A0_player.unkE0 & 1) {
        func_80015F44(D_800EC2A0_player.unk14, D_800EC2A0_player.unk94);
    } else {
        switch (D_800EC2A0_player.unk5E) {
        case 0x46:
        case 0x47:
        case 0x4C:
            func_80014AA4(D_800EC2A0_player.unk80, D_800EC2A0_player.unk68, D_800EC2A0_player.unk14, 1);
            break;
        default:
            func_80014AA4(&D_800EC2A0_player.unk60, D_800EC2A0_player.unk68, D_800EC2A0_player.unk14, 0);
            break;
        }
    }

    q = &D_800EC2A0_player;
    if (q->unkFE > 0) {
        squash(q);
    }

    if (D_800E69C2 == 1) {
        D_800F4BF0[3].vy -= D_800E53E0.unkA2 * 4;
        D_800F4BF0[3].vz -= D_800E53E0.unkA3 * 4;
    }
    func_80015524(q, D_800EC410.unk8158 == 6 ? 7 : 3);
    Model_ProjectVerts_80016A80(q);
    if ((q->unk138 >> 12) == 1 && (D_800EC410.unk8284 >> 12) != 1) {
        x = q->unk24;
        y = q->unk13C;
        z = q->unk2C;
        sc->unk10 = x;
        sc->unk12 = y;
        sc->unk14 = z;
        func_8002FB20(D_800E7980_viewMatrix);
        func_8002FB50(D_800E7980_viewMatrix);
        gte_ldv0(&sc->unk10);
        gte_rtps();
        gte_ReadSXY2(sxy);
        func_8001F454(D_800E7DC0, D_800EC2A0_player.unk0->unk6, sxy >> 16);
    }

    w = &D_800EC2A0_player;
    if (w->unk102 != 0) {
        shadow(w, sc);
    } else if (D_800E6990_cameraCtl.unk32 != 1 && D_800E6990_cameraCtl.unk46 != 1) {
        if (D_800F4E8E <= 0 || !(D_800F4E8E & 1)) {
            func_80015D78(2, w->unkF4 << 4, w->unkF5 << 4, w->unkF6 << 4);
            if (*(s32 *)&w->unkF4 != *(s32 *)&w->unkF8) {
                w->unkF4 = func_800463C4(w->unkF4, w->unkF8, 4);
                w->unkF5 = func_800463C4(w->unkF5, w->unkF9, 4);
                w->unkF6 = func_800463C4(w->unkF6, w->unkFA, 4);
            }
            Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, w);
            func_80015D78(3, 0, 0, 0);
        }
    }

    if (D_800E6990_cameraCtl.unk32 == 1) {
        if (D_800EC392_heldGadget == 4 && D_800F51E0_gadgets.unk4 == 1) {
            D_800F51E0_gadgets.unk4 = 0;
            D_800F51E0_gadgets.unk8 = 0;
            Gadget_StopSounds_8007A1E0(4);
        }
    } else if (func_80068BDC() != 0) {
        func_800161E0(&D_800EC1A0, &D_800E9F00, D_800E7DC0);
        Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, &D_800EC1A0);
        if (D_800E6990_cameraCtl.unk32 != 1 && (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x400) &&
            D_800EC388 > 0 && D_800F52A0 == 0) {
            func_8007C678();
        }
        if (D_800F52A0 > 0) {
            func_8007C72C();
        }
        func_80068C20();
    } else {
        r = &D_800F5290;
        if (r->unk18 != -1) {
            Sound_StopSE_80088144(r->unk1A, r->unk18);
            r->unk18 = -1;
            r->unk1A = -1;
        }
        switch (D_800EC392_heldGadget) {
        default:
            e = &D_800EC120[D_800EC392_heldGadget];
            func_800161E0(e, &D_800E9D20[e->unk0->unk4], D_800E7DC0);
            Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, e);
            break;
        case 4:
            func_800987C0();
            break;
        case 3:
            func_8009AE40();
            break;
        case 1:
            func_800990CC();
            break;
        case 0:
            func_8009A8E0();
            break;
        case 7:
            func_80099D24();
            break;
        case 5:
            func_8007A574();
            break;
        case 6:
            func_8009B2A0();
            break;
        case 2:
            func_80099E50();
            break;
        case 9:
            break;
        }
    }
    func_8005E030(1, 0xFFFFFF);

    u = &D_800EC2A0_player;
    sc->unk18 = u->unk1C;
    sc->unk1C = u->unk1E;
    sc->unk20 = u->unk20;
    if ((u16)(u->unk5E - 0xE) < 2) {
        sc->unk18 -= u->unk60.vx >> 8;
        sc->unk20 -= u->unk60.vz >> 8;
    }
    if (D_800E6990_cameraCtl.unk32 != 1 && D_800E6990_cameraCtl.unk46 != 1 && u->unk136 != 0) {
        func_8001F624(&sc->unk18, u->unk12C, 0x54, u->unk104);
    }
}
