#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0xB];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[6];
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 pad28[0xF8];
} Unk8016F3F8; /* size 0x120 */

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 pad18[2];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u8 pad1C[6];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u8 pad24[0x1A];
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u8 pad40[0x26];
} Unk8016E370; /* size 0x66 */

extern Unk8016F3F8 D_8016F3F8[];
extern Unk8016E370 D_8016E370[];
extern u32 D_8016F3D4;
extern u8 *D_80170F4C;

void func_801248FC(u8 arg0) {
    Unk8016F3F8 *p;
    Unk8016E370 *e;
    Unk8016E370 *e2;
    u8 *q;
    s32 tmp;
    s32 tmp2;
    u8 i;

    p = D_8016F3F8;
    p = &p[arg0];
    i = 0;
    if (p->unk27 != 0) {
        for (; i < 0x18; i++) {
            e = &D_8016E370[i];
            if (e->unk1A == 1) {
                q = (u8 *)(p->unkC + D_8016F3D4);
                if ((e->unk3E == q[3]) && (e->unk2 == q[4]) && (e->unk22 == p->unk20) &&
                    (e->unk6 == arg0) && (e->unk0 == 1)) {
                    tmp = q[2];
                    e->unk14 = e->unk0;
                    e->unk16 = tmp;
                }
            }
        }
        p->unkC += 5;
    } else {
        D_80170F4C[9] = ((u8 *)(p->unkC + D_8016F3D4))[2];
        for (; i < 0x18; i++) {
            e2 = &D_8016E370[i];
            if ((e2->unk4 == (p->unk0 & 0xF)) && (e2->unk22 == p->unk20) &&
                (e2->unk6 == arg0) && (e2->unk0 == 1)) {
                tmp2 = ((u8 *)(p->unkC + D_8016F3D4))[2];
                e2->unk14 = e2->unk0;
                e2->unk16 = tmp2;
            }
        }
        p->unkC += 3;
    }
}
