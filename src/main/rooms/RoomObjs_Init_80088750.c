#include "ctx.h"
#include "game.h"
#include "roommodel.h"

typedef struct Thing {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 pad6[3];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    s16 unk14[2];
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 pad22[4];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Thing;

extern Game D_800EC410_game;
typedef struct { u8 pad[0x214]; Thing *unk8214; u8 pad8218[0x28C - 0x218]; s16 unk828C; } Hi;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800B3444_kind13Obj;
extern s32 D_800B3448_pushBlockSeTimer;

extern s16 RoomObj_AreaMask_80088ACC(Thing *);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);
extern void func_8013FC00(s32);

s32 RoomObjs_Init_80088750(void) {
    SVECTOR v;
    RoomModel *n;
    s32 i;
    s32 k;
    s32 r;
    s32 c;
    s32 d;
    s16 res;
    u8 *b;
    s32 o8;

    D_800B3448_pushBlockSeTimer = 0;
    b = (u8 *)&D_800EC410_game;
    o8 = 0x8000;
    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        Hi *g = (Hi *)(b + o8);
        if (g->unk8214[i].unk18 & 0x8000) {
            res = 0;
        } else if (g->unk8214[i].unk12 != 0 && g->unk8214[i].unk12 != 9) {
            res = 0x1111;
        } else {
            res = RoomObj_AreaMask_80088ACC(&g->unk8214[i]);
        }
        g->unk8214[i].unk20 = res;
        do { if ((g->unk8214[i].unk18 & 0xF) == 3) goto next; } while (0);
        if (g->unk8214[i].unkE >= 0) {
            { s32 b = (s32)D_800B4E24_roomModels; n = (RoomModel *)(g->unk8214[i].unkE * 32 + b); }
            n->posX = g->unk8214[i].unk0;
            n->posY = g->unk8214[i].unk2;
            n->posZ = g->unk8214[i].unk4;
        }
        k = g->unk8214[i].unk12;
        if (k >= 3 && k < 7) {
            r = g->unk8214[i].unk1C;
            c = g->unk8214[i].unkC * r / 180;
            g->unk8214[i].unkC = c;
            d = r * 2;
            g->unk8214[i].unk1C = d;
            if (k == 5) {
                g->unk8214[i].unk32 = c / 5;
                g->unk8214[i].unk34 = d / 5;
            } else if (3 == k) {
                g->unk8214[i].unk2A *= 2;
                g->unk8214[i].unk2C *= 2;
                g->unk8214[i].unk2E *= 2;
                g->unk8214[i].unk36 = 0;
            }
        } else if (k == 8 || k == 12 || k == 14) {
            g->unk8214[i].unk32 = g->unk8214[i].unkC;
            if (k == 12) {
                { Thing *t = g->unk8214;
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
                Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[t[i].unkE].mtx); }
            }
        } else if (k == 13) {
            func_8013FC00(i);
            D_800B3444_kind13Obj = i;
        } else if (k == 2) {
            g->unk8214[i].unk2A *= 2;
            g->unk8214[i].unk2C *= 2;
            g->unk8214[i].unk2E *= 2;
            g->unk8214[i].unk36 = 0;
        }
    next:;
    }
    return 0;
}
