#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
    union {
        u32 w;
        u8 b[4];
    } unk4;
} Anim;

typedef struct Sub4 {
    u16 unk0;
    u16 unk2;
} Sub4;

typedef struct Struct10 {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct Struct28 {
    Sub4 unk0;
    s32 unk4;
    u32 unk8;
} Struct28;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    SVECTOR unk3C;
    u8 pad44[0xC];
    s32 unk50;
    u8 pad54[0x8];
    u16 unk5C;
    u16 unk5E;
    SVECTOR unk60;
    SVECTOR unk68;
    s32 unk70;
    SVECTOR unk74;
    s32 unk7C;
    SVECTOR unk80;
    u16 unk88;
    u16 unk8A;
    u16 unk8C;
    u16 unk8E;
    u8 pad90[0x48];
    SVECTOR unkD8;
    s32 unkE0;
    s32 unkE4;
    s16 unkE8;
    u8 padEA[0x2];
    s16 unkEC;
    u8 unkEE;
    u8 padEF[0x2];
    u8 unkF1;
    s8 unkF2;
    u8 padF3[0x9];
    u16 unkFC;
    s16 unkFE;
    u8 pad100[0x2];
    s16 unk102;
    s16 unk104;
    s16 unk106;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
    u16 unk138;
    u16 unk13A;
    s16 unk13C;
    u16 unk13E;
    u8 pad140[0x8];
    u16 unk148;
    u8 unk14A;
    u8 unk14B;
    u8 pad14C[0x4];
} Player;

typedef struct Pad {
    u8 pad0[0x158];
    u32 unk158;
    u8 pad15C[0x4];
    u32 unk160;
    u8 pad164[0x14];
    union {
        s32 w;
        struct {
            u16 lo;
            u16 hi;
        } h;
    } unk178;
    u16 unk17C;
    u16 unk17E;
    u16 unk180;
    u16 unk182;
    u8 pad184[0x10];
    SVECTOR unk194;
    SVECTOR unk19C;
    s32 unk1A4;
    s32 unk1A8;
    u16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    u16 unk1B2;
    u16 unk1B4;
    u16 unk1B6;
    u8 pad1B8[0x4];
    s16 unk1BC;
    u16 unk1BE;
} Pad;

typedef struct Scratch {
    SVECTOR unk0;
    SVECTOR unk8;
    SVECTOR unk10;
    u8 pad18[0x10];
    MATRIX unk28;
    Anim *unk48;
    s32 unk4C;
    s32 unk50;
    u32 unk54;
    u32 unk58;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u16 unk66;
    s32 unk68;
    s32 unk6C;
    u16 unk70;
    u16 unk72;
    u16 unk74;
    u16 unk76;
    u16 unk78;
    u16 unk7A;
    u16 unk7C;
    u16 unk7E;
    s32 unk80;
} Scratch;


typedef struct GfxT {
    s32 frame;
    u8 pad4[0x812E - 0x4];
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
    u8 pad8134[0x8158 - 0x8134];
    u16 unk8158;
    u16 unk815A;
    u8 pad815C[0x82D8 - 0x815C];
    s32 unk82D8;
} GfxT;

typedef struct Game {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x38 - 0x33];
    u8 unk38;
    u8 pad39[0x46 - 0x39];
    u8 unk46;
} Game;

typedef struct Tbl16 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Tbl16;

typedef struct Snd {
    u8 pad0[0x80];
    s32 unk80;
    u8 pad84[2];
    u16 unk86;
} Snd;

typedef struct Snd2 {
    u8 pad0[0x8E];
    s8 unk8E;
    s8 unk8F;
} Snd2;

typedef struct GlobalD {
    u8 pad0[8];
    s32 unk8;
    u8 padC[4];
    s32 unk10;
    u8 pad14[0x44 - 0x14];
    u8 unk44[0x2C];
} GlobalD;

typedef struct St51E0 {
    u32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x24 - 0x18];
    s16 unk24;
    u8 pad26[0x4C - 0x26];
    struct Ptr2C *unk4C;
    struct Ptr2C *unk50;
    u8 pad54[0x60 - 0x54];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} St51E0;

typedef struct St4E70 {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    s16 unk1E;
} St4E70;

typedef struct St5290 {
    u8 pad0[0x14];
    s16 unk14;
} St5290;

typedef struct Lim {
    s32 unk0;
    s32 unk4;
    u8 pad8[2];
    s16 unkA;
    u8 padC[2];
    s16 unkE;
} Lim;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Ptr2C {
    u8 pad0[0x2C];
    s32 unk2C;
} Ptr2C;

typedef struct Spad3D4 {
    u8 pad0[0xA];
    u16 unkA;
    u8 padC[4];
    u16 unk10;
} Spad3D4;

typedef struct Spad3F0 {
    u8 pad0[8];
    u16 unk8;
} Spad3F0;

typedef struct Unk721D0 {
    u16 unk0;
    u8 pad2[2];
    u16 unk4;
    u8 pad6[2];
    u16 unk8;
} Unk721D0;

extern int abs(int);
extern Player D_800EC2A0_player;
extern GfxT D_800EC410;
extern Pad D_800E53E0;
extern Game D_800E6990_cameraCtl;
extern Snd *D_800B4E30;
extern Snd2 *D_800B4E84;
extern void (*D_800B4E88)(void);
extern void (*D_800B4E80)(void);
extern GlobalD D_800E3950;
extern Tbl16 D_800F4EA0[];
extern St51E0 D_800F51E0_gadgets;
extern St4E70 D_800F4E70;
extern s32 D_800EC0D4_gravt;
extern s32 D_800EC0F4_runsp;
extern s32 D_800EC0EC_tobim;
extern St5290 D_800F5290;
extern Lim D_800AF040[];
extern s32 D_800F4EA8;
extern void (*D_800B048C_playerActions[])(void);
extern MATRIX D_800AE820;
extern MATRIX D_800AE840;

extern u8 *Mem_Smalloc_8008C17C();
extern void func_80012C0C(Struct10 *arg0, u16 arg1);
extern s32 func_80025D84(Struct10 *arg0);
extern void func_80025C80(s32, u8 *);
extern void func_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Mem_Sfree_8008C144(void *);
extern void func_80032AFC(s32);
extern s16 Ground_HeightAt_800433D0(s32 x, s32 y, s32 z, void *p);
extern Unk721D0 *func_800721D0(s32 arg0);
extern s32 Game_NoQuitPending_8005DD14(void);
extern s32 PlayerCond_OnGround_80065344(void);
extern void func_8007B3D4(s32);
extern void func_80142808(void);
extern void func_8007C300(void);
extern s32 func_800679D4(void);
extern void func_80067D0C(void);
extern void func_80068244(void);
extern void func_80068694(void);
extern void func_80068838(void);
extern void func_80068B3C(void);
extern void func_80068B7C(void);
extern void Player_SetState_80064268(s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void func_8006BFE4(void);
extern s32 func_80079858(s32, s32, s32);
extern void Player_Damage_8005E720(s32);
extern void func_80066CF0(void *, void *, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_80014824(void *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80067A7C(void);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8006BF70(void);
extern void func_80066B3C(s32);
extern s32 func_800669FC(s32);
extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void func_8006C348(s32);
extern void func_80048450(void);
extern void func_8004B530(void);
extern void func_800689CC(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void func_80066900(SVECTOR *);
extern void func_8006B76C(void);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 func_80065850(void);
extern void func_80066640(void);
extern void func_800660F4(void);
extern void func_80011F6C(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void func_80067028(void);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void func_80063688(void);
extern void func_800644B4(s32, s32);

// Spike's per-frame update in stages and the Time Station, called by
// Game_InGame_8005BF90 unless D_800EC410+0x8100 bit 0 is set (then
// func_80063688 runs instead). Works on D_800EC2A0_player (position +0x24/28/2C,
// cookies +0xE8) and the controller. When the held object's kind
// (D_800EC2A0_player.unk50 >> 28) is 8 and Game_NoQuitPending_8005DD14() agrees, it reports a
// capture: exit reason 16 (0x21 in room 0x57).
void Player_Update_800607E0(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR sv10;
    VECTOR pad18;
    Anim *e;
    u32 s2;
    s32 v;
    s32 a;
    s32 lim;
    s32 d;

    if (D_800EC410.unk8158 == 0) {
        if (D_800EC410.unk815A != 0xB && D_800E53E0.unk178.w == 0 &&
            !(D_800E53E0.unk158 & 0xEFF) && D_800EC2A0_player.unk24 == D_800EC2A0_player.unk130 &&
            D_800EC2A0_player.unk28 == D_800EC2A0_player.unk132 && D_800EC2A0_player.unk2C == D_800EC2A0_player.unk134 &&
            D_800E6990_cameraCtl.unk38 != 1) {
            if (++D_800EC2A0_player.unk148 >= 0x385 && D_800EC2A0_player.unk5E < 2) {
                if (D_800EC2A0_player.unk14B) {
                    func_8007B3D4(10);
                } else if (!D_800EC2A0_player.unk14A) {
                    Struct28 s28;
                    Struct10 s38;
                    u8 s50[8];
                    u8 *h;
                    s32 base;
                    s32 k;
                    h = Mem_Smalloc_8008C17C(0xA000);
                    D_800B4E30 = (Snd *)Mem_Smalloc_8008C17C(0x88);
                    D_800B4E30->unk80 = (s32)h;
                    func_80012C0C(&s38, 0x13);
                    base = func_80025D84(&s38);
                    do {} while (0);
                    k = D_800EC410.frame & 7;
                    if (D_800EC410.unk82D8 == k) {
                        k = (k + 1) % 8;
                    }
                    D_800EC410.unk82D8 = k;
                    D_800B4E30->unk86 = k;
                    func_80025C80(base + k * 20, (u8 *)&s28);
                    s50[0] = 0x80;
                    func_80012360(0xE, s50, D_800E3950.unk44, 0);
                    s28.unk4 = D_800B4E30->unk80;
                    s28.unk8 = 0x14;
                    func_80012360(2, &s28, D_800E3950.unk44, 0);
                    func_80012360(0x20, &s28, D_800E3950.unk44, (s32)&D_800EC2A0_player.unk14B);
                    D_800EC2A0_player.unk14A = 1;
                    Game_Transition_8005D130(3, 0, 0);
                    D_800E3950.unk8 = 0;
                    D_800E3950.unk10 = -1;
                }
            }
        } else {
            D_800EC2A0_player.unk148 = 0;
            if (D_800EC2A0_player.unk14B) {
                Mem_Sfree_8008C144((void *)D_800B4E30->unk80);
                Mem_Sfree_8008C144(D_800B4E30);
                func_80032AFC(0);
            }
        }
    }

    if (D_800E6990_cameraCtl.unk32 == 1 || D_800E6990_cameraCtl.unk38 == 1 || D_800E6990_cameraCtl.unk46 == 1 ||
        D_800EC410.unk815A == 0xB || D_800EC2A0_player.unkE8 == 0) {
        if (D_800EC410.unk815A == 0xB || D_800EC2A0_player.unkE8 == 0) {
            sc->unk54 = 0;
            sc->unk58 = 0;
        } else {
            if (D_800E6990_cameraCtl.unk32 == 1) {
                sc->unk54 = D_800E53E0.unk158 & 0xFA;
                sc->unk58 = D_800E53E0.unk160;
            }
            if (D_800E6990_cameraCtl.unk38 == 1 || D_800E6990_cameraCtl.unk46 == 1) {
                sc->unk54 = D_800E53E0.unk158 & 0x2F0;
                sc->unk58 = D_800E53E0.unk160;
            }
        }
        sc->unk5C = 0;
        sc->unk64 = 0;
        if (D_800E6990_cameraCtl.unk46 == 1 && D_800EC410.unk815A != 0xB) {
            sc->unk5E = D_800E53E0.unk178.h.hi;
            sc->unk66 = D_800E53E0.unk182;
        } else {
            sc->unk5E = 0;
            sc->unk66 = 0;
        }
        sc->unk70 = 0x1000;
        sc->unk74 = 0x1000;
        sc->unk60 = 0;
        sc->unk62 = 0;
        sc->unk68 = 0;
        sc->unk6C = 0;
        sc->unk72 = 0;
        sc->unk76 = 0;
        sc->unk78 = 0;
        sc->unk7A = 0;
        sc->unk7C = 0;
        sc->unk7E = 0;
        sc->unk80 = 1;
    } else {
        sc->unk54 = D_800E53E0.unk158;
        sc->unk58 = D_800E53E0.unk160;
        sc->unk5C = D_800E53E0.unk178.h.lo;
        sc->unk5E = D_800E53E0.unk178.h.hi;
        sc->unk60 = D_800E53E0.unk17C;
        sc->unk62 = D_800E53E0.unk17E;
        sc->unk64 = D_800E53E0.unk180;
        sc->unk66 = D_800E53E0.unk182;
        sc->unk68 = D_800E53E0.unk1A4;
        sc->unk6C = D_800E53E0.unk1A8;
        sc->unk72 = D_800E53E0.unk1AE;
        sc->unk70 = D_800E53E0.unk1AC;
        sc->unk76 = D_800E53E0.unk1B2;
        sc->unk74 = D_800E53E0.unk1B0;
        sc->unk78 = D_800E53E0.unk1B4;
        sc->unk7A = D_800E53E0.unk1B6;
        sc->unk7C = D_800E53E0.unk1BC;
        sc->unk80 = 0;
        sc->unk7E = D_800E53E0.unk1BE;
    }

    sc->unk48 = (Anim *)(D_800EC2A0_player.unk5E < 0x80 ? D_800F4EA0[0].unk4 : D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4);
    sc->unk4C = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk8;
    sc->unk50 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unkC;
    D_800EC2A0_player.unk12C = Ground_HeightAt_800433D0(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C, &D_800EC2A0_player.unk104);
    if ((*(u16 *)0x1F8003F8 & 0xF) == 1) {
        D_800EC2A0_player.unk136 = 0;
    } else {
        D_800EC2A0_player.unk136 = 1;
    }

    if (((u32)D_800EC2A0_player.unk50 >> 28) == 8) {
        SVECTOR s28;
        Unk721D0 *t = func_800721D0((s16)D_800EC2A0_player.unk50);
        s28.vx = t->unk0;
        s28.vy = t->unk4 - 0x80;
        s28.vz = t->unk8;
        if (Game_NoQuitPending_8005DD14()) {
            if (D_800EC410.unk812E == 0x57) {
                Game_Transition_8005D130(0x21, D_800EC410.unk812E, D_800EC410.unk8132);
            } else {
                Game_Transition_8005D130(0x10, D_800EC410.unk812E, D_800EC410.unk8132);
            }
        }
        D_800EC2A0_player.unk50 = 0;
    } else if (D_800EC410.unk8158 != 0xD && D_800EC2A0_player.unkE8 > 0) {
        if (D_800EC2A0_player.unkE0 & 2) {
            if (PlayerCond_OnGround_80065344() == 0 || (D_800E53E0.unk158 & 0xA)) {
                func_8007B3D4(5);
            } else {
                D_800EC2A0_player.unk34 = 0;
            }
        }
        if ((D_800EC2A0_player.unkE0 & 4) && D_800EC410.unk8158 != 6 && D_800EC2A0_player.unk34 >= 0) {
            func_8007B3D4(6);
        }
        if ((D_800EC2A0_player.unkE0 & 0x10) && D_800EC2A0_player.unkE8 > 0) {
            Snd2 *s = D_800B4E84;
            if (!(D_800EC2A0_player.unkE4 & 0x10)) {
                if (s->unk8F >= 2) {
                    s->unk8F--;
                } else if (D_800EC410.unk8158 == 0) {
                    if (D_800F51E0_gadgets.unk0 & 8) {
                        func_8007B3D4(3);
                    } else if ((D_800F51E0_gadgets.unk0 & 4) && s->unk8E > 0) {
                        func_8007B3D4(1);
                    }
                }
            }
        }
    }

    D_800EC2A0_player.unkE4 = D_800EC2A0_player.unkE0;
    switch (D_800EC410.unk8158) {
    case 1:
        D_800B4E88();
        return;
    case 3:
        D_800B4E80();
        return;
    case 2:
        func_80142808();
        return;
    case 8:
        func_8007C300();
        return;
    case 5:
        func_800679D4();
        func_80067D0C();
        goto L62CC8;
    case 6:
        func_800679D4();
        func_80068244();
        goto L62CC8;
    case 7:
        func_800679D4();
        func_80068694();
        goto L62CC8;
    case 10:
        func_80068838();
        goto L62CC8;
    case 12:
        func_80068B3C();
        return;
    case 13:
        func_80068B7C();
        return;
    L610D8:
        D_800EC2A0_player.unk60 = D_800EC2A0_player.unkD8;
        D_800EC2A0_player.unk114 = D_800EC2A0_player.unkD8.vx << 5;
        D_800EC2A0_player.unk11C = D_800EC2A0_player.unkD8.vz << 5;
        Player_SetState_80064268(6);
        Sound_PlaySE_800878D0(0x27);
        goto L613A0;
    L61128:
        D_800EC2A0_player.unk114 = D_800E53E0.unk194.vx * D_800E53E0.unk180 >> 2;
        D_800EC2A0_player.unk11C = D_800E53E0.unk194.vz * D_800E53E0.unk180 >> 2;
        D_800EC2A0_player.unk74 = D_800E53E0.unk194;
        goto L613A0;
    }

    sc->unk0.vy = 0;
    sc->unk0.vx = D_800EC2A0_player.unk30 - D_800EC2A0_player.unk114;
    sc->unk0.vz = D_800EC2A0_player.unk38 - D_800EC2A0_player.unk11C;
    if (func_80030200(&sc->unk0, &sc->unk0) > 0x100) {
        D_800EC2A0_player.unk30 /= 4;
        D_800EC2A0_player.unk38 /= 4;
    }
    if (D_800EC2A0_player.unk118 - D_800EC2A0_player.unk34 >= 8 && D_800EC2A0_player.unk34 < 0) {
        D_800EC2A0_player.unk34 = D_800EC2A0_player.unk118 - 7;
    }
    do {
    if (D_800EC2A0_player.unkE0 & 8) {
        goto L610D8;
    }
    if (D_800EC2A0_player.unkE0 & 0x40) {
        v = D_800EC2A0_player.unk28 - 1;
        D_800EC2A0_player.unk34 = -0x6E;
        D_800EC2A0_player.unk28 = v;
        Player_SetState_80064268(0x2C);
        func_8006BFE4();
        if (D_800E53E0.unk178.h.lo != 0) {
            goto L61128;
        }
        D_800EC2A0_player.unk74 = D_800EC2A0_player.unk60;
        goto L613A4;
    }
    if (D_800EC2A0_player.unkE0 & 0x20) {
        switch (D_800EC2A0_player.unk5E) {
        case 0:
            v = D_800EC2A0_player.unk28 - 1;
            D_800EC2A0_player.unk34 = -0x3C;
            D_800EC2A0_player.unk28 = v;
            Player_SetState_80064268(8);
            break;
        case 9:
            v = D_800EC2A0_player.unk34;
            if (abs(v) < 0x26) {
                D_800EC2A0_player.unk34 = v - 0x14;
                D_800EC2A0_player.unk74 = D_800EC2A0_player.unk60;
                Player_SetState_80064268(0x35);
            }
            break;
        case 0x36:
            func_8007B3D4(0xD);
            break;
        }
    } } while (0);
    D_800EC2A0_player.unk114 = (D_800EC2A0_player.unk30 << 12) + D_800EC2A0_player.unk108;
    D_800EC2A0_player.unk11C = (D_800EC2A0_player.unk38 << 12) + D_800EC2A0_player.unk110;
L613A0:
L613A4:
    D_800EC2A0_player.unk13A = D_800EC2A0_player.unk138;
    D_800EC2A0_player.unk138 = func_80079858(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
    if ((D_800EC2A0_player.unk138 >> 12) == 1) {
        Spad3D4 *q = (Spad3D4 *)0x1F8003D4;
        D_800EC2A0_player.unk13E = q->unkA;
        D_800EC2A0_player.unk13C = q->unkA - q->unk10;
        if (D_800EC2A0_player.unk28 - D_800EC2A0_player.unk13C < 0x100 && D_800EC2A0_player.unkE8 > 0) {
            St4E70 *r = &D_800F4E70;
            s32 t = r->unk18;
            if (t < 0x258) {
                t += 0xF;
                if (t > 0x258) {
                    t = 0x258;
                    Sound_PlaySE_800878D0(0x41);
                }
                if (t < 0x1C2 && r->unk1A != 0) {
                    Sound_PlaySE_800878D0(0x40);
                }
            }
            D_800F4E70.unk18 = t;
            D_800F4E70.unk1A = 0;
        } else if ((u16)(D_800EC2A0_player.unk5E - 0x46) < 2) {
            s32 t = D_800F4E70.unk18 - 1;
            if (t < 0x96) {
                if (D_800EC410.frame == (u32)D_800EC410.frame / 10 * 10) {
                    Sound_PlaySE_800878D0(0x23);
                }
            } else if (t < 0x12C) {
                if (D_800EC410.frame == (u32)D_800EC410.frame / 25 * 25) {
                    Sound_PlaySE_800878D0(0x23);
                }
            }
            D_800F4E70.unk18 = t;
            D_800F4E70.unk1A = 1;
            if (t <= 0) {
                Player_Damage_8005E720(5);
            }
        }
    }

    switch (D_800EC2A0_player.unk5E) {
    case 0x49:
    case 0x4A:
        D_800EC2A0_player.unk30 = 0;
        D_800EC2A0_player.unk34 = 0;
        D_800EC2A0_player.unk38 = 0;
        D_800EC2A0_player.unk10C = 0;
        D_800EC2A0_player.unk114 = 0;
        D_800EC2A0_player.unk11C = 0;
    case 0x46:
    case 0x47:
    case 0x4C:
        switch (D_800EC2A0_player.unk138 & 0xF) {
        case 0:
            if (D_800EC2A0_player.unk5E != 0x47) {
                D_800EC2A0_player.unk10C -= 0x800;
            }
            break;
        case 1:
            D_800EC2A0_player.unk34 /= 2;
            if (D_800EC2A0_player.unk28 - 0x9C < D_800EC2A0_player.unk13C) {
                D_800EC2A0_player.unk10C += 0x2000;
            }
            break;
        case 2:
            D_800EC2A0_player.unk10C += 0x5000;
            break;
        }
        D_800EC2A0_player.unk34 = D_800EC2A0_player.unk34 < -0x10 ? -0x10 : (D_800EC2A0_player.unk34 > 0x10 ? 0x10 : D_800EC2A0_player.unk34);
        break;
    case 0x4D:
        D_800EC2A0_player.unk30 = 0;
        D_800EC2A0_player.unk34 = 0;
        D_800EC2A0_player.unk38 = 0;
        break;
    default:
        D_800EC2A0_player.unk10C += D_800EC0D4_gravt << 7;
        break;
    }
    D_800EC2A0_player.unk124 = D_800EC2A0_player.unk118 = (D_800EC2A0_player.unk34 << 12) + D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk10C = D_800EC2A0_player.unk110 = D_800EC2A0_player.unk120 = D_800EC2A0_player.unk128 = 0;
    if (func_800679D4()) {
        sc->unk48 = (Anim *)(D_800EC2A0_player.unk5E < 0x80 ? D_800F4EA0[0].unk4 : D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4);
        sc->unk4C = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk8;
        sc->unk50 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unkC;
        if (D_800EC2A0_player.unk5E >= 0x80) {
            Player_SetState_80064268(D_800EC2A0_player.unk12C > D_800EC2A0_player.unk28 ? 0x24 : 0);
        }
    }
    a = sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.w & 0xF;
    sc->unk8 = D_800EC2A0_player.unk60;
    if (D_800E6990_cameraCtl.unk46 != 1) {
        switch (a) {
        case 0:
            if (sc->unk5C) {
                sc->unk8 = D_800E53E0.unk194;
                if (sc->unk8.vx == 0 && sc->unk8.vz == 0) {
                    sc->unk8 = D_800EC2A0_player.unk60;
                }
            }
            break;
        case 1:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0.unk194;
                func_80066CF0(&sc->unk10, &sc->unk8, 0x71);
            }
            break;
        case 2:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0.unk194;
                func_80066CF0(&sc->unk10, &sc->unk8, 0x155);
            }
            break;
        case 4:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0.unk194;
                func_80066CF0(&sc->unk10, &sc->unk8, 0x71);
            }
            {
            s32 t;
            t = 0;
            if (D_800E53E0.unk178.h.lo == 0) {
                if (D_800E53E0.unk158 & 0x200) {
                    t = 0x300;
                } else if (D_800E53E0.unk158 & 0xA) {
                    t = -0x300;
                }
            } else if (D_800E53E0.unk158 & 0x200) {
                t = 0x300;
            } else {
                t = D_800E53E0.unk180 * 6 - 0x300;
            }
            if (D_800EC2A0_player.unk7C - t > 0x20) {
                D_800EC2A0_player.unk7C -= 0x20;
            } else if (D_800EC2A0_player.unk7C - t < -0x20) {
                D_800EC2A0_player.unk7C += 0x20;
            } else {
                D_800EC2A0_player.unk7C = t;
            }
            }
            sc->unk10.vx = 0;
            sc->unk10.vy = func_8002FB70(D_800EC2A0_player.unk7C);
            sc->unk10.vz = -func_8002FC40(D_800EC2A0_player.unk7C);
            func_80014824(&sc->unk8, &sc->unk28);
            func_800300D0(&sc->unk28, &sc->unk10, &D_800EC2A0_player.unk80);
            break;
        case 5:
            if (!(D_800E53E0.unk158 & 0x200) && D_800E53E0.unk178.h.hi) {
                sc->unk10.vy = 0;
                sc->unk10.vx = -D_800E53E0.unk19C.vx;
                sc->unk10.vz = -D_800E53E0.unk19C.vz;
                func_80066CF0(&sc->unk10, &sc->unk8, 0x38);
            }
            break;
        case 6:
            if (sc->unk5E) {
                sc->unk10 = D_800E53E0.unk19C;
                func_80066CF0(&sc->unk10, &sc->unk8, 0x155);
            }
            break;
        case 7:
            func_80066CF0(&D_800EC2A0_player.unk74, &D_800EC2A0_player.unk60, 0x155);
            sc->unk8 = D_800EC2A0_player.unk60;
            break;
        case 8:
            func_800300D0(&D_800AE820, &D_800EC2A0_player.unk60, &sc->unk8);
            break;
        case 9:
            func_800300D0(&D_800AE840, &D_800EC2A0_player.unk60, &sc->unk8);
            break;
        case 10:
            if (sc->unk8.vx >= 0x800) {
                sc->unk8.vx = 0x1000;
            } else if (sc->unk8.vx < -0x7FF) {
                sc->unk8.vx = -0x1000;
            } else {
                sc->unk8.vx = 0;
            }
            if (sc->unk8.vz >= 0x800) {
                sc->unk8.vz = 0x1000;
            } else if (sc->unk8.vz < -0x7FF) {
                sc->unk8.vz = -0x1000;
            } else {
                sc->unk8.vz = 0;
            }
            func_80030200(&sc->unk8, &sc->unk8);
            break;
        }
    }
    func_80030200(&sc->unk8, &D_800EC2A0_player.unk60);
    func_80067A7C();
    if (D_800E6990_cameraCtl.unk46 == 1) {
        D_800EC2A0_player.unk128 = 0;
        D_800EC2A0_player.unk120 = 0;
        D_800EC2A0_player.unk5C++;
    } else {
        switch (sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.b[1]) {
        case 0:
            D_800EC2A0_player.unk128 = 0;
            D_800EC2A0_player.unk120 = 0;
            D_800EC2A0_player.unk5C++;
            break;
        case 1:
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk114 * 4000 / 4096;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk11C * 4000 / 4096;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.unk5C++;
            break;
        case 2:
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.vx / 2 * sc->unk64 >> 2;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.vz / 2 * sc->unk64 >> 2;
            D_800EC2A0_player.unk5C++;
            break;
        case 3:
            if (D_800E53E0.unk178.h.lo != 0) {
                if (D_800E53E0.unk1B0 > 0) {
                    D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.vx * sc->unk64 / 8;
                    D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.vz * sc->unk64 / 8;
                } else {
                    D_800EC2A0_player.unk120 = 0;
                    D_800EC2A0_player.unk128 = 0;
                }
            } else {
                D_800EC2A0_player.unk128 = 0;
                D_800EC2A0_player.unk120 = 0;
            }
            D_800EC2A0_player.unk8A += D_800E53E0.unk180 << 5;
            if (D_800EC2A0_player.unk8A >= 0x1000) {
                D_800EC2A0_player.unk8A -= 0x1000;
                D_800EC2A0_player.unk5C++;
            }
            break;
        case 4:
            D_800EC2A0_player.unk120 = (D_800EC2A0_player.unk60.vx * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.unk128 = (D_800EC2A0_player.unk60.vz * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.unk5C++;
            break;
        case 5:
            D_800EC2A0_player.unk120 = sc->unk64 * D_800E53E0.unk194.vx * D_800EC0EC_tobim >> 10;
            D_800EC2A0_player.unk128 = sc->unk64 * D_800E53E0.unk194.vz * D_800EC0EC_tobim >> 10;
            D_800EC2A0_player.unk5C++;
            break;
        case 6:
            D_800EC2A0_player.unk8A += D_800EC2A0_player.unk8E;
            D_800EC2A0_player.unk120 = 0;
            D_800EC2A0_player.unk128 = 0;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.unk8C = 0xFFFF;
            D_800EC2A0_player.unk5C += D_800EC2A0_player.unk8A / 4096;
            D_800EC2A0_player.unk8A %= 4096;
            break;
        case 7:
            D_800EC2A0_player.unk120 = (D_800E53E0.unk194.vx * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.unk128 = (D_800E53E0.unk194.vz * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.unk5C++;
            break;
        case 8:
            D_800EC2A0_player.unk120 = 0;
            D_800EC2A0_player.unk128 = 0;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.unk5C++;
            break;
        case 9:
            D_800EC2A0_player.unk120 = 0;
            D_800EC2A0_player.unk124 = 0;
            D_800EC2A0_player.unk128 = 0;
            D_800EC2A0_player.unk5C++;
            break;
        case 10:
            D_800EC2A0_player.unk120 = D_800E53E0.unk194.vx << 3;
            D_800EC2A0_player.unk128 = D_800E53E0.unk194.vz << 3;
            D_800EC2A0_player.unk5C++;
            break;
        case 11:
            if (D_800E53E0.unk178.h.lo != 0) {
                D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.vx * sc->unk64 / 8;
                D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.vz * sc->unk64 / 8;
            } else {
                D_800EC2A0_player.unk128 = 0;
                D_800EC2A0_player.unk120 = 0;
            }
            D_800EC2A0_player.unk5C++;
            break;
        case 12:
            if (D_800EC2A0_player.unk5E == 0x46) {
                D_800EC2A0_player.unk120 = 0;
                D_800EC2A0_player.unk124 = -0xA000;
                D_800EC2A0_player.unk128 = 0;
                if ((sc->unk58 & 0xA) && D_800F5290.unk14 == 0) {
                    D_800F5290.unk14 = 0x1E;
                }
            } else if (sc->unk54 & 0xA) {
                D_800EC2A0_player.unk120 = D_800EC2A0_player.unk80.vx << 5;
                D_800EC2A0_player.unk124 = D_800EC2A0_player.unk80.vy << 5;
                D_800EC2A0_player.unk128 = D_800EC2A0_player.unk80.vz << 5;
                D_800EC2A0_player.unk5C++;
                if ((sc->unk58 & 0xA) && D_800F5290.unk14 == 0) {
                    D_800F5290.unk14 = 0x1E;
                } else {
                    Pad_Vibrate_8001418C(1, 0x4A, 2);
                }
            } else {
                D_800EC2A0_player.unk120 = D_800EC2A0_player.unk80.vx * 21;
                D_800EC2A0_player.unk124 = D_800EC2A0_player.unk80.vy * 21;
                D_800EC2A0_player.unk128 = D_800EC2A0_player.unk80.vz * 21;
            }
            {
                St5290 *r = &D_800F5290;
                s32 t = r->unk14;
                if (t > 0) {
                    Pad_Vibrate_8001418C(1, t * 8, 1);
                    if (t == 0x1C) {
                        Sound_PlaySE_800878D0(0x3E);
                    }
                    if (t >= 0xB) {
                        func_8006BF70();
                    }
                    r->unk14 = t - 1;
                }
            }
            func_80066B3C(0x1000);
            D_800EC2A0_player.unk5C++;
            break;
        case 14:
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk114 * 3800 / 4096;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk11C * 3800 / 4096;
            D_800EC2A0_player.unk124 = D_800EC2A0_player.unk124 * 3800 / 4096;
            D_800EC2A0_player.unk5C++;
            break;
        case 15:
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.vx * D_800EC0F4_runsp >> 3;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.vz * D_800EC0F4_runsp >> 3;
            func_800669FC(0x6000);
            D_800EC2A0_player.unk5C++;
            break;
        case 16:
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.vx * D_800EC0F4_runsp >> 4;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.vz * D_800EC0F4_runsp >> 4;
            if (D_800F51E0_gadgets.unk6 != 0) {
                D_800EC2A0_player.unk114 = D_800EC2A0_player.unk120;
                D_800EC2A0_player.unk11C = D_800EC2A0_player.unk128;
                D_800F51E0_gadgets.unk6 = 0;
                Sound_PlaySE_800878D0(0x27);
            }
            D_800EC2A0_player.unk5C++;
            break;
        }
    }
    if (D_800EC2A0_player.unkE8 > 0) {
        sv10.vy = 0x200;
        sv10.vx = -D_800EC2A0_player.unk104;
        sv10.vz = -D_800EC2A0_player.unk106;
        func_80030200(&sv10, &sv10);
        if (D_800EC2A0_player.unk28 >= D_800EC2A0_player.unk12C) {
            volatile Spad3F0 *q = (volatile Spad3F0 *)0x1F8003F0;
            SVECTOR b;
            s2 = (q->unk8 >> 1) & 7;
            v = func_80046638(D_800EC2A0_player.unk104, 0x200, 0);
            if (v) {
                D_800EC2A0_player.unk120 = (D_800EC2A0_player.unk120 << 9) / v;
            }
            v = func_80046638(D_800EC2A0_player.unk106, 0x200, 0);
            if (v) {
                D_800EC2A0_player.unk128 = (D_800EC2A0_player.unk128 << 9) / v;
            }
            if (q->unk8 & 1) {
                if (s2 != 0) {
                    if (s2 < 4 && D_800EC2A0_player.unk5E != 0x4D) {
                        Player_SetState_80064268(0x4D);
                        func_8006C348(s2);
                        Pad_Vibrate_8001418C(1, 0x96, 0xC);
                        D_800EC2A0_player.unkF1 = 0xF;
                        Player_Damage_8005E720(1);
                        if (D_800E6990_cameraCtl.unk32 == 1) {
                            func_80048450();
                        }
                        if (D_800E6990_cameraCtl.unk46 == 1) {
                            func_8004B530();
                        }
                        switch (s2) {
                        case 1:
                            Sound_PlaySE_800878D0(0x34);
                            break;
                        case 2:
                            Sound_PlaySE_800878D0(0x33);
                            break;
                        case 3:
                            Sound_PlaySE_800878D0(0x35);
                            break;
                        }
                    }
                } else {
                    Player_Damage_8005E720(5);
                    Player_SetState_80064268(0x2D);
                    func_800689CC(10);
                    if (D_800EC2A0_player.unkF2 == 4) {
                        Gadget_Switch_8007ACC4(4, 4);
                    }
                    goto L62CC8;
                }
            } else if (s2 < 8) {
                if (s2 >= 6) {
                    func_800669FC(0);
                    if ((D_800EC2A0_player.unk70 & 0xF0) != 0xA0) {
                        func_80066900(&sv10);
                    }
                    if (D_800EC2A0_player.unk34 < 0) {
                        D_800EC2A0_player.unk114 = D_800EC2A0_player.unk120 >> 1;
                        D_800EC2A0_player.unk11C = D_800EC2A0_player.unk128 >> 1;
                    }
                    D_800EC2A0_player.unk120 += D_800EC2A0_player.unk104 * 56;
                    D_800EC2A0_player.unk128 += D_800EC2A0_player.unk106 * 56;
                    func_800669FC(0x4000);
                } else {
                    goto lim_block;
                }
            } else {
            lim_block:
                lim = D_800AF040[s2].unkE;
                if (!D_800EC2A0_player.unkEE || D_800EC2A0_player.unk104 > lim || D_800EC2A0_player.unk104 < -lim ||
                    D_800EC2A0_player.unk106 > lim || D_800EC2A0_player.unk106 < -lim) {
                    func_800669FC(D_800AF040[s2].unk4);
                    D_800EC2A0_player.unkEE = 0;
                    D_800EC2A0_player.unk120 += D_800EC2A0_player.unk104 * 56;
                    D_800EC2A0_player.unk128 += D_800EC2A0_player.unk106 * 56;
                }
                if ((D_800EC2A0_player.unkE0 & 0x4000000) || D_800EC2A0_player.unkEC == -1) {
                    s32 t = D_800EC2A0_player.unk70 & 0xF0;
                    if (t != 0xA0 && t != 0xC0) {
                        lim = D_800AF040[s2].unkA;
                        if (lim < abs(D_800EC2A0_player.unk104) || lim < abs(D_800EC2A0_player.unk106)) {
                            func_80066900(&sv10);
                        }
                    }
                }
                if (D_800EC2A0_player.unkEE) {
                    if (func_800669FC(D_800AF040[s2].unk0)) {
                        D_800EC2A0_player.unkEE = 0;
                        if (s2 == 5 && (D_800EC2A0_player.unk70 & 0xF0) == 0x30 && (D_800EC410.frame & 0x20)) {
                            Sound_PlaySE_800878D0(0x83);
                        }
                    }
                } else {
                    func_8006B76C();
                    if ((D_800EC2A0_player.unk70 & 0xF0) == 0xA0 && D_800EC2A0_player.unk34 < 0) {
                        D_800EC2A0_player.unk114 = D_800EC2A0_player.unk120 >> 1;
                        D_800EC2A0_player.unk11C = D_800EC2A0_player.unk128 >> 1;
                    }
                    if (func_800669FC(D_800AF040[s2].unk4) == 0) {
                        D_800EC2A0_player.unkEE = 1;
                    }
                }
            }
            if (D_800EC2A0_player.unk5E == 0x2F) {
                s32 x = D_800EC2A0_player.unk30;
                s32 z = D_800EC2A0_player.unk38;
                if ((abs(x) + abs(z)) / 2 >= 0xB) {
                    SVECTOR c;
                    func_800A3820(&c, 0, 8);
                    c.vx = D_800EC2A0_player.unk24;
                    c.vy = D_800EC2A0_player.unk28;
                    c.vz = D_800EC2A0_player.unk2C;
                    b = c;
                    Effect_Spawn_80069918(4, &b);
                }
            }
            if (D_800EC2A0_player.unk5E == 0x48 && D_800EC2A0_player.unk5C % 5 == 0) {
                SVECTOR b2;
                SVECTOR c2;
                func_800A3820(&c2, 0, 8);
                c2.vx = D_800EC2A0_player.unk24 + func_8002FB70(D_800EC410.frame * 360) / 32;
                c2.vy = D_800EC2A0_player.unk28 - func_8002FB70(D_800EC410.frame * 360) / 32 - 0x80;
                c2.vz = D_800EC2A0_player.unk2C + func_8002FC40(D_800EC410.frame * 360) / 32;
                b2 = c2;
                Effect_Spawn_80069918(0x103, &b2);
            }
            D_800EC2A0_player.unkEC = s2;
        } else {
            D_800EC2A0_player.unkEC = -1;
            func_800669FC(D_800EC2A0_player.unk5E == 0x2B ? 0x3000 : 0x1000);
        }
        if (func_80065850()) {
            Player_SetState_80064268(0x46);
            func_80066640();
            switch (D_800EC2A0_player.unkF2) {
            case 4:
                D_800F51E0_gadgets.unk4 = 0;
                D_800F51E0_gadgets.unk8 = 0;
                D_800F51E0_gadgets.unkC = 0;
                D_800F51E0_gadgets.unk10 = 0;
                D_800F51E0_gadgets.unk14 = 0;
                break;
            case 3:
                D_800F51E0_gadgets.unk24 = 0;
                break;
            }
        }
    } else if ((D_800EC2A0_player.unk70 & 0xF0) != 0xE0) {
        Player_SetState_80064268(0x22);
        func_800660F4();
        func_80011F6C((D_800EC410.frame & 1) ? 0xD : 0xF);
    }
    Player_CheckTransitions_80064A38(D_800F4EA8);
    if (D_800EC2A0_player.unkF2 != 9) {
        Player_CheckTransitions_80064A38(sc->unk4C);
    }
    if (sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.b[2]) {
        D_800B048C_playerActions[sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.b[2]]();
    }
L62CC8:
    func_80067028();
    if (D_800EC410.unk8158 == 0xA) {
        D_800EC2A0_player.unk70 = 0x12;
    } else {
        u32 w = sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.w;
        D_800EC2A0_player.unk70 = ((w >> 24) & 0xF) | ((w >> 28) << 4);
    }
    if (D_800EC2A0_player.unk102 != 0) {
        D_800EC2A0_player.unk70 &= 0xF0;
    }
    v = sc->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4.b[0];
    switch ((u32)v >> 4) {
    case 0:
        D_800EC2A0_player.unk68.vz = 0;
        D_800EC2A0_player.unk68.vx = 0;
        D_800EC2A0_player.unk68.vy = 0x1000;
        break;
    case 1:
        sv10.vx /= 4;
        sv10.vz /= 4;
        sv10.vx = (sv10.vx + D_800EC2A0_player.unk68.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.unk68.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.unk68);
        break;
    case 2:
        sv10.vx /= 2;
        sv10.vz /= 2;
        sv10.vx = (sv10.vx + D_800EC2A0_player.unk68.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.unk68.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.unk68);
        break;
    case 3:
        sv10.vx = (sv10.vx + D_800EC2A0_player.unk68.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.unk68.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.unk68);
        break;
    case 4:
        sv10.vy = 0x1000;
        D_800EC2A0_player.unk68.vy = 0x1000;
        if (D_800EC2A0_player.unk5E == 0x46) {
            sv10.vx = 0;
            sv10.vz = 0;
        } else {
            sv10.vx = -(D_800E53E0.unk19C.vx * D_800E53E0.unk182) >> 8;
            sv10.vz = -(D_800E53E0.unk19C.vz * D_800E53E0.unk182) >> 8;
        }
        { u32 dd;
        v = sv10.vx - (dd = D_800EC2A0_player.unk68.vx);
        if (abs(v) > 0x80) {
            if (v > 0) {
                D_800EC2A0_player.unk68.vx = dd + 0x80;
            } else {
                D_800EC2A0_player.unk68.vx = dd - 0x80;
            }
        } else {
            D_800EC2A0_player.unk68.vx = sv10.vx;
        } }
        { u32 dd;
        v = sv10.vz - (dd = D_800EC2A0_player.unk68.vz);
        if (abs(v) > 0x80) {
            if (v > 0) {
                D_800EC2A0_player.unk68.vz = dd + 0x80;
            } else {
                D_800EC2A0_player.unk68.vz = dd - 0x80;
            }
        } else {
            D_800EC2A0_player.unk68.vz = sv10.vz;
        } }
        break;
    }
    D_800EC2A0_player.unk3C = D_800EC2A0_player.unk60;
    if (D_800EC2A0_player.unkF2 == 1 && D_800EC2A0_player.unk5E == 0x81) {
        u16 t;
        D_800EC2A0_player.unk8C = 0xFFFE;
        if (D_800E53E0.unk1AE < 0) {
            t = sc->unk48[2].unk0;
        } else {
            t = sc->unk48[2].unk2;
        }
        if (D_800EC2A0_player.unk88 != t) {
            D_800EC2A0_player.unk88 = t;
            D_800EC2A0_player.unk8A = 0;
        }
        {
            s32 t;
            v = abs(D_800E53E0.unk1AE * 4);
            v = v < 0 ? 0 : (v > 0x1000 ? 0x1000 : v);
            if (v - D_800EC2A0_player.unk8A > 0x80) {
                D_800EC2A0_player.unk8A += 0x80;
            } else if (v - D_800EC2A0_player.unk8A < -0x80) {
                D_800EC2A0_player.unk8A -= 0x80;
            } else {
                D_800EC2A0_player.unk8A = v;
            }
        }
        if (D_800EC410.unk815A != 0xB) {
            if (D_800EC2A0_player.unkE8 > 0 && (D_800EC2A0_player.unk12C > D_800EC2A0_player.unk28 || D_800E53E0.unk1BC >= 0x29)) {
                Eff *f = func_80072280();
                if (f) {
                    f->unk18 = D_800EC2A0_player.unk60;
                    f->unk0 = D_800F51E0_gadgets.unk60;
                    f->unk4 = D_800F51E0_gadgets.unk62;
                    f->unk8 = D_800F51E0_gadgets.unk64;
                    f->unk20 = 0x80;
                    Collision_Set_80071EA4(8, f, &D_800EC2A0_player);
                    f->unk24 = 0x100;
                    f->unk26 = 0;
                }
            }
        }
    }
    if (D_800EC2A0_player.unkF2 == 0) {
        if (D_800F51E0_gadgets.unk4C && D_800F51E0_gadgets.unk4C->unk2C) {
            Pad_Vibrate_8001418C(0, 1, 1);
        }
        if (D_800F51E0_gadgets.unk50 && D_800F51E0_gadgets.unk50->unk2C) {
            Pad_Vibrate_8001418C(0, 1, 1);
        }
        D_800F51E0_gadgets.unk4C = 0;
        D_800F51E0_gadgets.unk50 = 0;
    }
    {
        if (D_800EC2A0_player.unkF2 == 6 && D_800EC2A0_player.unk5E == 0x84 && D_800EC2A0_player.unk34 < -7) {
            Eff *f = func_80072280();
            if (f) {
                f->unk18.vx = 0;
                f->unk18.vy = -0x1000;
                f->unk18.vz = 0;
                f->unk0 = D_800EC2A0_player.unk24;
                f->unk4 = D_800EC2A0_player.unk28 - 0x100;
                f->unk8 = D_800EC2A0_player.unk2C;
                f->unk20 = 0x80;
                Collision_Set_80071EA4(6, f, &D_800EC2A0_player);
                f->unk24 = 0x12;
                f->unk26 = 0x201;
            }
        }
    }
    if (D_800EC2A0_player.unkF2 == 7 && D_800EC410.unk815A != 0xB &&
        (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x400)) {
        Gadget_Switch_8007ACC4(7, 7);
    }
    D_800EC2A0_player.unk120 += D_800EC2A0_player.unk108;
    D_800EC2A0_player.unk124 += D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk128 += D_800EC2A0_player.unk110;
    D_800EC2A0_player.unk120 = D_800EC2A0_player.unk120 < -0x40000 ? -0x40000 : (D_800EC2A0_player.unk120 > 0x40000 ? 0x40000 : D_800EC2A0_player.unk120);
    D_800EC2A0_player.unk128 = D_800EC2A0_player.unk128 < -0x40000 ? -0x40000 : (D_800EC2A0_player.unk128 > 0x40000 ? 0x40000 : D_800EC2A0_player.unk128);
    D_800EC2A0_player.unk124 = D_800EC2A0_player.unk124 < -0x80000 ? -0x80000 : (D_800EC2A0_player.unk124 > 0x80000 ? 0x80000 : D_800EC2A0_player.unk124);
    if (D_800EC2A0_player.unk124 == 0x80000) {
        D_800EC2A0_player.unkFC++;
    } else {
        D_800EC2A0_player.unkFC = 0;
    }
    D_800EC2A0_player.unkE0 = 0;
    func_80063688();
    {
        s32 x;
        s32 y;
        s32 z;
        D_800EC2A0_player.unk30 = x = D_800EC2A0_player.unk120 / 4096;
        D_800EC2A0_player.unk34 = y = D_800EC2A0_player.unk124 / 4096;
        D_800EC2A0_player.unk38 = z = D_800EC2A0_player.unk128 / 4096;
        D_800EC2A0_player.unk108 = D_800EC2A0_player.unk120 - (x << 12);
        D_800EC2A0_player.unk10C = D_800EC2A0_player.unk124 - (y << 12);
        D_800EC2A0_player.unk110 = D_800EC2A0_player.unk128 - (z << 12);
        D_800EC2A0_player.unk114 = x;
        D_800EC2A0_player.unk11C = z;
        D_800EC2A0_player.unk118 = y;
    }
    D_800EC2A0_player.unk130 = D_800EC2A0_player.unk24;
    D_800EC2A0_player.unk132 = D_800EC2A0_player.unk28;
    D_800EC2A0_player.unk134 = D_800EC2A0_player.unk2C;
    sc->unk48 = (Anim *)(D_800EC2A0_player.unk5E < 0x80 ? D_800F4EA0[0].unk4 : D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4);
    sc->unk50 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unkC;
    func_800644B4((s32)sc->unk48, D_800F4EA0[0].unkC);
    if (D_800EC2A0_player.unkF2 != 9) {
        func_800644B4((s32)sc->unk48, sc->unk50);
    }
    if (D_800EC2A0_player.unk8C > 0xFFFD) {
        D_800EC2A0_player.unk8C = 0;
    } else if (D_800EC2A0_player.unk8C != 0) {
        D_800EC2A0_player.unk8C--;
    }
    if (D_800EC2A0_player.unkFE > 0) {
        D_800EC2A0_player.unkFE--;
    }
    if (D_800F4E70.unk1E > 0) {
        D_800F4E70.unk1E--;
    }
    if (D_800EC410.unk8158 == 0xA) {
        if (D_800E53E0.unk178.w != 0 || (D_800E53E0.unk158 & 0xFFF) || D_800EC2A0_player.unk148 == 0) {
            func_8007B3D4(0);
        } else {
            D_800EC2A0_player.unk148--;
        }
    }
}
