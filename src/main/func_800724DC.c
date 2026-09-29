#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x1E - 0x18];
    s16 unk1E;
    u8 pad20[0x2A - 0x20];
    u16 unk2A;
    s32 unk2C;
    u8 pad30[0x34 - 0x30];
    s16 unk34;
    u8 pad36[2];
} Thing;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    Thing *unk4;
    s32 unk8;
    struct Node *unkC;
    struct Node *unk10;
} Node;

typedef struct {
    u8 pad0[0x8214];
    Thing *unk8214;
    u8 pad8218[0x828C - 0x8218];
    s16 unk828C;
    u8 pad828E[0x8298 - 0x828E];
    s16 unk8298;
} Game;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x5E - 0x3C];
    u16 unk5E;
} Cam;

typedef struct {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0x158 - 0x104];
    u16 unk158;
} Unk800F4410;

typedef struct {
    s16 x;
    s16 y;
} Lim;

extern Cam D_800EC2A0_player;
extern Game D_800EC410;
extern Node *D_800B21B8;
extern s16 D_800B21A4;
extern s16 D_800B21A8;
extern s16 D_800B21AA;
extern s16 D_800B21AC;
extern Thing *D_800B2198;
extern Unk800F4410 D_800F4410;
extern Lim D_800EC060;
extern s16 D_800EC388;
extern s32 D_800B2210;

extern void func_800724B4(void);
extern void func_80072334(Thing *);
extern s32 func_80072078(Thing *);
extern s32 func_800730AC(s16, Thing *);
extern void func_80072C48(Thing *);
extern void func_80072A74(Thing *);
extern void func_80072D88(Thing *);
extern void func_80072E24(Thing *);
extern s32 func_800734B0(s16, Thing *);
extern void func_80072E2C(Thing *, s16, s32);
extern void func_80063F24(void);
extern void func_80079328(Thing *, s32);
extern void func_8007780C(Node *);
extern void func_800780E8(s16, Node *);
extern void func_80078918(s16, Node *);
extern void func_80077D78(s16, Node *);
extern void func_80077F48(s16, Node *);
extern void func_80072448(void);

s32 func_800724DC(void) {
    Node *n;
    Node *next;
    Thing *o;
    Game *g;
    s32 i;
    s32 t;

    if (D_800EC2A0_player.unk5E == 0x2D) {
        D_800EC2A0_player.unk24 += D_800EC2A0_player.unk30;
        D_800EC2A0_player.unk28 += D_800EC2A0_player.unk34;
        D_800EC2A0_player.unk2C += D_800EC2A0_player.unk38;
        return 0;
    }
    n = D_800B21B8;
    D_800B21A4 = 0;
    g = &D_800EC410;
    g->unk8298 = -1;
    for (i = g->unk828C - 1; i >= 0; i--) {
        g->unk8214[i].unk1E = -1;
    }
    func_800724B4();
    for (; n != 0; n = next) {
        o = n->unk4;
        t = n->unk0;
        next = n->unkC;
        switch (t) {
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            if (o->unk2A == 0) {
                func_80072334(o);
                func_80072078(o);
            }
            break;
        }
        o->unk2C = 0;
    }
    for (n = D_800B21B8; n != 0; n = next) {
        D_800B21AC = n->unk0;
        o = n->unk4;
        next = n->unkC;
        switch (n->unk0) {
        case 1:
            *D_800B2198 = *o;
            D_800B21A8 = D_800B21AA = -1;
            if (D_800F4410.unk158 == 2) {
                func_800730AC(1, o);
                break;
            }
            if (D_800F4410.unk158 == 6) {
                D_800B21A8 = o->unk34;
            } else if (D_800F4410.unk158 == 5) {
                D_800B21AA = o->unk34;
                o->unk14 = 0;
                o->unkC = 0;
            }
            o->unk34 = -1;
            func_80072C48(o);
            func_80072D88(o);
            func_80072E24(o);
            func_800730AC(1, o);
            func_80072E2C(o, n->unk0, func_800734B0(n->unk0, o));
            func_80063F24();
            func_80079328(o, 1);
            break;
        case 2:
            *D_800B2198 = *o;
            o->unk34 = -1;
            func_80072A74(o);
            func_80072D88(o);
            func_80072E24(o);
            func_800730AC(2, o);
            func_80072E2C(o, n->unk0, func_800734B0(n->unk0, o));
            func_80079328(o, 2);
            break;
        case 3:
        case 4:
        case 5:
            func_8007780C(n);
            break;
        case 6:
        case 7:
        case 12:
        case 13:
            func_800730AC(n->unk0, o);
        case 8:
        case 14:
        case 15:
            func_800780E8(n->unk0, n);
            o->unk2A--;
            break;
        case 9:
            if (D_800F4410.unk100 == 0 && D_800EC388 > 0) {
                func_80078918(n->unk0, n);
            }
            break;
        case 10:
        case 11:
            break;
        case 16:
            func_80077D78(n->unk0, n);
            o->unk2A--;
            break;
        case 17:
            func_80077F48(n->unk0, n);
            o->unk2A--;
            break;
        }
        o->unk0 = o->unk0 < -((D_800EC060.x - 1) << 8) ? -((D_800EC060.x - 1) << 8) : (o->unk0 > ((D_800EC060.x - 1) << 8) ? ((D_800EC060.x - 1) << 8) : o->unk0);
        o->unk8 = o->unk8 < -((D_800EC060.y - 1) << 8) ? -((D_800EC060.y - 1) << 8) : (o->unk8 > ((D_800EC060.y - 1) << 8) ? ((D_800EC060.y - 1) << 8) : o->unk8);
    }
    func_80072448();
    D_800B2210 = 0;
    return 0;
}
