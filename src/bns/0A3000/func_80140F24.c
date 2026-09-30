#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x24 - 0x10];
    s16 unk24;
    s16 pad26;
    s16 unk28;
    u8 pad2A[0x38 - 0x2A];
} Unk56;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x18 - 6];
} Unk24;

typedef struct {
    u8 pad0[0x8214];
    Unk56 *unk8214;
    u8 pad8218[0x10];
    Unk24 *unk8228;
} Main;

typedef struct {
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
    s16 unk14;
    s16 unk16;
} Ctrl;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x20 - 0x16];
} Model;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x58 - 0x30];
    s16 unk58;
} RcCar;

extern Main D_800EC410;
extern Model *D_800B4E24;
extern Player D_800EC2A0_player;
extern RcCar D_800F5AE0_rcCar;
extern u16 D_800AE9D0;

extern void Sound_PlaySEAt_80087AF8(s32, void *);

s32 func_80140F24(Ctrl *p) {
    Unk56 *e;
    Unk56 *f;
    Unk24 *u;
    s32 half;
    s32 v;
    s32 ox;
    s32 oz;

    e = &D_800EC410.unk8214[p->unk4];
    switch (p->unk2) {
    case 0:
        p->unk6 += p->unkC;
        e->x = e->unk24 - p->unk6;
        e->z = e->unk28 - (p->unk6 * p->unk14) / (e->unk24 - p->unk10);
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk10 = e->x;
            D_800B4E24[e->unkE].unk14 = e->z;
        }
        if (p->unk8 >= 0) {
            u = &D_800EC410.unk8228[p->unk8];
            f = &D_800EC410.unk8214[u->unk4];
            if (e->z + e->unkA > f->z - f->unkA && e->z - e->unkA < f->z + f->unkA &&
                e->x - f->x < e->unk6 + f->unk6) {
                half = f->unkA / 2;
                if ((e->z - f->z < 0 ? -(e->z - f->z) : (e->z - f->z)) < half) {
                    p->unk14 = (e->unk28 - e->z) / ((e->unk24 - f->x) / p->unkE);
                    p->unk16 = p->unkE;
                    p->unk2 = 1;
                } else {
                    p->unk16 = p->unkC;
                    if (e->z < f->z) {
                        p->unk14 = -p->unkC;
                    } else {
                        p->unk14 = p->unkC;
                    }
                    p->unk2 = 2;
                }
                Sound_PlaySEAt_80087AF8(0xB6, e);
                p->unk6 = 0;
                break;
            }
        }
        if (e->x < p->unk10) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * 0x740) / 256);
            p->unk14 = v - 0x3A0;
            if (v - 0x3A0 < 0) {
                p->unk14 = v - 0x520;
            } else {
                p->unk14 = v - 0x220;
            }
            p->unk14 += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->unk24);
        }
        break;
    case 1:
        if (++p->unk6 >= 0x1F) {
            p->unk2 = 2;
            p->unk6 = 0;
        }
        break;
    case 2:
        ox = e->x;
        oz = e->z;
        e->x += p->unk16;
        e->z += p->unk14;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk10 = e->x;
            D_800B4E24[e->unkE].unk14 = e->z;
        }
        if (D_800EC2A0_player.unk58 == p->unk4) {
            D_800EC2A0_player.posX += e->x - ox;
            D_800EC2A0_player.posZ += e->z - oz;
        }
        if (D_800F5AE0_rcCar.unk58 == p->unk4) {
            D_800F5AE0_rcCar.unk24 += e->x - ox;
            D_800F5AE0_rcCar.unk2C += e->z - oz;
        }
        if (e->x > e->unk24) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * 0x740) / 256);
            p->unk14 = v - 0x3A0;
            if (v - 0x3A0 < 0) {
                p->unk14 = v - 0x520;
            } else {
                p->unk14 = v - 0x220;
            }
            p->unk2 = 0;
            p->unk14 += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->unk24);
        }
        break;
    }
    return 0;
}
