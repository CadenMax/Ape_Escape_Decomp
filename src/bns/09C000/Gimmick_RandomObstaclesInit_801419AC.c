#include "ctx.h"
#include "roommodel.h"

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} E38;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x6];
    s16 unkA;
    u8 padC[0x18 - 0xC];
} E18;

typedef struct {
    u8 pad0[0x214];
    E38 *unk214;
    u8 pad218[0x10];
    E18 *unk228;
} Tables;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Ctrl;

extern Tables D_800F4410_gameHi;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;

// Room 0x4A randomises its obstacles: keeps unkA of the unk8 obstacle entries (spawn entries 1..unk8). The first loop indexes spawnEntries with b[i] (still -1) instead of the new index, so its reset of state goes to entry -1.
s32 Gimmick_RandomObstaclesInit_801419AC(Ctrl *p) {
    s16 a[20];
    s16 b[20];
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    E18 *e;
    E38 *t;

    for (i = 0; i < 20; i++) {
        b[i] = -1;
        a[i] = -1;
    }
    for (i = 0; i < p->unk8; i++) {
        a[i] = i + 1;
        e = &D_800F4410_gameHi.unk228[b[i]];
        e->unk2 = 0;
    }
    for (i = 0; i < p->unk8 - p->unkA; i++) {
        r = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) % (p->unk8 - i);
        k = 0;
        for (j = 0; j < p->unk8; j++) {
            if (a[j] >= 0) {
                if (r == k) {
                    k = j;
                    break;
                }
                k++;
            }
        }
        b[i] = a[k];
        a[k] = -1;
    }
    for (i = 0; i < p->unk8 - p->unkA; i++) {
        if (b[i] >= 0) {
            e = &D_800F4410_gameHi.unk228[b[i]];
            e->unk2 = 3;
            if (e->unkA >= 0) {
                t = &D_800F4410_gameHi.unk214[e->unkA];
                t->unk18 |= 0x8000;
                if (t->unkE >= 0) {
                    D_800B4E24_roomModels[t->unkE].areaMask = 0;
                }
            }
        }
    }
    return 0;
}
