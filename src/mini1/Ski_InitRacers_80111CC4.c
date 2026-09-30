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

extern Node *D_801404A8 __attribute__((section(".data")));
extern s16 D_80140472 __attribute__((section(".data")));
extern s16 D_801404DE __attribute__((section(".data")));
extern u16 D_800BCEC0;
extern s16 D_800BCE7E;
extern s16 D_800BCE48;
extern s16 D_800BCE68;
extern s16 D_800BCE40;
extern s16 D_800BCEAC;
extern s16 D_800BCE9E;
extern Obj D_80141E30[];
extern void *D_80173D88[];
extern u8 D_8016F7C8[][0x58];
extern s16 D_80179D58[];
extern s16 D_80173DD0[];
extern s16 D_80173DF0[];
extern s16 D_80173DE0[];
extern s16 D_80173DC0[];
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
        t0 = D_801404A8[0].next;
        i = t0;
        while (t0 != 0) {
            s32 t = D_801404A8[i].next;
            last = i;
            i = t;
            t0 = t;
        }
    }
    Ski_AssignListeners_80112214();
    Ski_InitModels_8010F10C();
    for (i = 0; i < 5; i++) {
        p = &D_80141E30[i];
        Ski_ResetRacer_80111B78(p, i);
        if (!(D_800BCEC0 & 0x400)) {
            D_80173D88[i] = (void *)0x1F800000;
            if (D_800BCE7E == 0) {
                if (i) p->unk72 = i; else p->unk72 = i;
            } else {
                p->unk72 = D_800BCE48;
            }
        } else {
            D_80173D88[i] = D_8016F7C8[i];
            p->unk72 = i;
            if (i == D_80179D58[0]) {
                p->unk72 = D_800BCE48;
            }
            if (i == D_80179D58[1]) {
                p->unk72 = D_800BCE68;
            }
        }
        if ((D_800BCEC0 & 0x480) != 0x80 || D_800BCE48 == i) {
            j = 0;
            if (!(D_800BCEC0 & 0x80)) {
                for (j = 0; j < 5; j++) {
                    if (D_80179D58[j] == i) {
                        break;
                    }
                }
            }
            if (j < 5) {
                p->x = D_80173DD0[j] << 10;
                p->z = D_80173DF0[j] << 10;
                p->unk38 = p->y = D_80173DE0[j] << 8;
                p->unk18 = D_80173DC0[j] << 6;
                p->unk5A = last;
            }
        } else {
            do {
                r = (Ski_Rand_8011EF80() & 0xFFF) % D_80140472;
                for (j = 0; j < i; j++) {
                    if (D_80141E30[j].unk5A == D_801404A8[r].next) {
                        break;
                    }
                }
            } while ((D_801404A8[r].flags & 0xF000) == 0x1000 || j != i || r == 0);
            n = &D_801404A8[r];
            nx = n->next;
            p->x = (n->x + n->w / 2) << 10;
            p->z = (n->z + n->d / 2) << 10;
            p->y = Ski_GetTerrainHeight_80117324(p->x >> 10, p->z >> 10) >> 2;
            p->unk38 = p->y;
            p->unk18 = (0x800 - (s16)Ski_Atan2_8011DD7C((D_801404A8[nx].x + D_801404A8[nx].w / 2) - (D_801404A8[r].x + D_801404A8[r].w / 2), (D_801404A8[nx].z + D_801404A8[nx].d / 2) - (D_801404A8[r].z + D_801404A8[r].d / 2))) << 6;
            p->unk5A = nx;
        }
    }
    for (i = D_800BCE40; i < 5; i++) {
        D_80141E30[D_80179D58[i]].unk50 = -2;
    }
    D_800BCEAC = 0;
    if (D_801404DE == 0) {
        D_800BCE9E = 0;
    }
    Ski_InitCpuThinkOrder_8010E91C();
}
