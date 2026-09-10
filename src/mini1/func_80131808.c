#include "ctx.h"

typedef struct Unk8017DB30 {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u8  unk02;
    /* 0x03 */ u8  unk03;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u8  pad08[0x22 - 0x08];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u8  pad24[0x36 - 0x24];
    /* 0x36 */ s8  unk36;
    /* 0x37 */ u8  pad37[1];
    /* 0x38 */ s16 unk38;
    /* 0x3A */ u8  unk3A;
    /* 0x3B */ u8  pad3B[0x40 - 0x3B];
    /* 0x40 */ u8  unk40;
    /* 0x41 */ u8  pad41[0x66 - 0x41];
} Unk8017DB30;

typedef struct Unk8017EBB8 {
    /* 0x00 */ u8  unk00;
    /* 0x01 */ u8  pad01[0x0C - 0x01];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8  pad10[0x20 - 0x10];
    /* 0x20 */ u8  unk20;
    /* 0x21 */ u8  pad21[0x120 - 0x21];
} Unk8017EBB8;

typedef struct Unk8018070C {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 unk0A;
} Unk8018070C;

typedef struct Unk8017EBB4 {
    /* 0x00 */ u8  pad00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8  pad06[0x10 - 0x06];
} Unk8017EBB4;

extern Unk8017DB30 D_8017DB30[];
extern Unk8017EBB8 D_8017EBB8[];
extern Unk8018070C *D_8018070C;
extern Unk8017EBB4 *D_8017EBB4;
extern u8 *D_8017EB94;

extern s16 func_8012FD68(u8, u8, s8, u8, s32);

void func_80131808(u8 arg0) {
    Unk8017EBB8 *sp;
    Unk8017DB30 *e;
    Unk8017EBB4 *q;
    s16 ret;
    u8 i;

    sp = D_8017EBB8;
    sp += arg0;
    D_8018070C->unk0A = D_8017EB94[sp->unk0C + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30[i];
        if (e->unk04 == (sp->unk00 & 0xF) && e->unk22 == sp->unk20 &&
            e->unk06 == arg0 && e->unk00 == 1) {
            ret = func_8012FD68(e->unk40, e->unk02, e->unk36,
                                D_8018070C->unk0A, e->unk3A);
            q = D_8017EBB4;
            q += i;
            q->unk04 = ret;
            e->unk38 = D_8017EB94[sp->unk0C + 1];
        }
    }
    sp->unk0C += 2;
}
