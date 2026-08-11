#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[6];
    u8 unk27;
    u8 pad28[0xF8];
} Unk5B80;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0xC];
    s16 unk14;
    s16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x1A];
    u16 unk3E;
    u8 pad40[0x26];
} Unk08B0;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} UnkAnim;

typedef struct {
    u8 pad0[9];
    u8 unk9;
} UnkB4EA0;

extern Unk5B80 D_800F5B80[];
extern Unk08B0 D_800E08B0[];
extern u32 D_800E1914;
extern UnkB4EA0 *D_800B4EA0;

void func_8009ED28(u8 arg0) {
    Unk5B80 *p;
    Unk08B0 *q;
    Unk08B0 *q2;
    UnkAnim *r;
    u16 i;
    s16 tmp;
    s16 tmp2;

    p = D_800F5B80;
    p += arg0;
    i = 0;
    if (p->unk27 != 0) {
        do {
            q = &D_800E08B0[i];
            if (q->unk1A == 1) {
                r = (UnkAnim *)(p->unkC + D_800E1914);
                if (q->unk3E == r->unk3 && q->unk2 == r->unk4 &&
                    q->unk22 == p->unk20 && q->unk6 == arg0 && q->unk0 == 1) {
                    tmp = r->unk2;
                    q->unk14 = q->unk0;
                    q->unk16 = tmp;
                }
            }
            i++;
        } while (i < 0x18);
        p->unkC += 5;
    } else {
        D_800B4EA0->unk9 = ((UnkAnim *)(p->unkC + D_800E1914))->unk2;
        do {
            q2 = &D_800E08B0[i];
            if (q2->unk4 == (p->unk0 & 0xF) && q2->unk22 == p->unk20 &&
                q2->unk6 == arg0 && q2->unk0 == 1) {
                tmp2 = ((UnkAnim *)(p->unkC + D_800E1914))->unk2;
                q2->unk14 = q2->unk0;
                q2->unk16 = tmp2;
            }
            i++;
        } while (i < 0x18);
        p->unkC += 3;
    }
}
