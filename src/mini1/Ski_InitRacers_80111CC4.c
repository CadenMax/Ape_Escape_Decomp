#include "ctx.h"

typedef struct {
    s16 x;
    s16 z;
    s16 w;
    s16 d;
    s16 next;
    s16 flags;
} Node;

typedef struct {
    s32 x;
    s32 z;
    s32 y;
    u8 padC[0xC];
    s32 unk18;
    u8 pad1C[0x1C];
    s32 unk38;
    u8 pad3C[0x14];
    s16 unk50;
    u8 pad52[8];
    s16 unk5A;
    u8 pad5C[0x16];
    s16 unk72;
    u8 pad74[0xC];
} Obj;

extern Node *D_801404A8_courseNodes __attribute__((section(".data")));
extern s16 D_80140472_courseNodeCount __attribute__((section(".data")));
extern s16 D_801404DE_hasReplay __attribute__((section(".data")));
extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCE7E_sameCharMode;
extern s16 D_800BCE48_player1Char;
extern s16 D_800BCE68_player2Char;
extern s16 D_800BCE40_racerCount;
extern s16 D_800BCEAC;
extern s16 D_800BCE9E;
extern Obj D_80141E30_racers[];
extern void *D_80173D88[];
extern u8 D_8016F7C8[][0x58];
extern s16 D_80179D58_gridOrder[];
extern s16 D_80173DD0_gridX[];
extern s16 D_80173DF0_gridZ[];
extern s16 D_80173DE0_gridY[];
extern s16 D_80173DC0_gridAngle[];
extern void Ski_AssignListeners_80112214(void);
extern void Ski_InitModels_8010F10C(void);
extern void Ski_ResetRacer_80111B78(Obj *, s16);
extern s32 Ski_Rand_8011EF80(void);
extern s32 Ski_GetTerrainHeight_80117324(s32, s32);
extern s32 Ski_Atan2_8011DD7C(s32, s32);
extern void Ski_InitCpuThinkOrder_8010E91C(void);

void Ski_InitRacers_80111CC4(void) {
    s16 last;
    s16 k;
    s16 i;
    s16 r;
    s16 j;
    s16 nx;
    Obj *p;
    Node *n;
    Node *m;

    last = 0;
    {
        s32 t0;
        t0 = D_801404A8_courseNodes[0].next;
        i = t0;
        while (t0 != 0) {
            s32 t = D_801404A8_courseNodes[i].next;
            last = i;
            i = t;
            t0 = t;
        }
    }
    Ski_AssignListeners_80112214();
    Ski_InitModels_8010F10C();
    for (i = 0; i < 5; i++) {
        p = &D_80141E30_racers[i];
        Ski_ResetRacer_80111B78(p, i);
        if (!(D_800BCEC0_raceFlags & 0x400)) {
            D_80173D88[i] = (void *)0x1F800000;
            if (D_800BCE7E_sameCharMode == 0) {
                if (i) p->unk72 = i; else p->unk72 = i;
            } else {
                p->unk72 = D_800BCE48_player1Char;
            }
        } else {
            D_80173D88[i] = D_8016F7C8[i];
            p->unk72 = i;
            if (i == D_80179D58_gridOrder[0]) {
                p->unk72 = D_800BCE48_player1Char;
            }
            if (i == D_80179D58_gridOrder[1]) {
                p->unk72 = D_800BCE68_player2Char;
            }
        }
        if ((D_800BCEC0_raceFlags & 0x480) != 0x80 || D_800BCE48_player1Char == i) {
            j = 0;
            if (!(D_800BCEC0_raceFlags & 0x80)) {
                for (j = 0; j < 5; j++) {
                    if (D_80179D58_gridOrder[j] == i) {
                        break;
                    }
                }
            }
            if (j < 5) {
                p->x = D_80173DD0_gridX[j] << 10;
                p->z = D_80173DF0_gridZ[j] << 10;
                p->unk38 = p->y = D_80173DE0_gridY[j] << 8;
                p->unk18 = D_80173DC0_gridAngle[j] << 6;
                p->unk5A = last;
            }
        } else {
            do {
                r = (Ski_Rand_8011EF80() & 0xFFF) % D_80140472_courseNodeCount;
                for (j = 0; j < i; j++) {
                    if (D_80141E30_racers[j].unk5A == D_801404A8_courseNodes[r].next) {
                        break;
                    }
                }
            } while ((D_801404A8_courseNodes[r].flags & 0xF000) == 0x1000 || j != i || r == 0);
            n = &D_801404A8_courseNodes[r];
            nx = n->next;
            p->x = (n->x + n->w / 2) << 10;
            p->z = (n->z + n->d / 2) << 10;
            p->y = Ski_GetTerrainHeight_80117324(p->x >> 10, p->z >> 10) >> 2;
            p->unk38 = p->y;
            p->unk18 = (0x800 - (s16)Ski_Atan2_8011DD7C((D_801404A8_courseNodes[nx].x + D_801404A8_courseNodes[nx].w / 2) - (D_801404A8_courseNodes[r].x + D_801404A8_courseNodes[r].w / 2), (D_801404A8_courseNodes[nx].z + D_801404A8_courseNodes[nx].d / 2) - (D_801404A8_courseNodes[r].z + D_801404A8_courseNodes[r].d / 2))) << 6;
            p->unk5A = nx;
        }
    }
    for (i = D_800BCE40_racerCount; i < 5; i++) {
        D_80141E30_racers[D_80179D58_gridOrder[i]].unk50 = -2;
    }
    D_800BCEAC = 0;
    if (D_801404DE_hasReplay == 0) {
        D_800BCE9E = 0;
    }
    Ski_InitCpuThinkOrder_8010E91C();
}
