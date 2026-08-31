#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0x0B];
    /* 0x0C */ u8 *unkC;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[0x06];
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 pad28[0xF8];
} StructEBB8;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[0x1A];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u8 pad24[0x18];
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u8 pad40[0x26];
} StructDB30;

extern StructEBB8 D_8017EBB8[];
extern StructDB30 D_8017DB30[];
extern u32 D_8017EB94;
extern u8 *D_8018070C;

void func_801305FC(u8 arg0) {
    StructEBB8 *p;
    StructDB30 *q;
    u8 *seq;
    u8 val;
    u8 i;

    p = D_8017EBB8;
    p = &p[arg0];
    val = 240 / (60 - (p->unkC + D_8017EB94)[2] * 58 / 127);
    if (p->unk27 != 0) {
        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30[i];
            if (q->unk4 == (p->unk0 & 0xF)) {
                seq = p->unkC + D_8017EB94;
                if (q->unk3E == seq[3] && q->unk2 == seq[4] && q->unk22 == p->unk20 && q->unk6 == arg0 && q->unk0 == 1) {
                    q->unk3C = val;
                }
            }
        }
        p->unkC += 5;
    } else {
        D_8018070C[0xC] = val;
        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30[i];
            if (q->unk4 == (p->unk0 & 0xF) && q->unk22 == p->unk20 && q->unk6 == arg0 && q->unk0 == 1) {
                q->unk3C = val;
            }
        }
        p->unkC += 3;
    }
}
