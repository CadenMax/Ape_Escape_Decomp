#include "ctx.h"

typedef struct Unk8016E370 {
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
} Unk8016E370;

typedef struct Unk8016F3F8 {
    /* 0x00 */ u8  unk00;
    /* 0x01 */ u8  pad01[0x0C - 0x01];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8  pad10[0x20 - 0x10];
    /* 0x20 */ u8  unk20;
    /* 0x21 */ u8  pad21[0x120 - 0x21];
} Unk8016F3F8;

typedef struct Unk80170F4C {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 unk0A;
} Unk80170F4C;

typedef struct Unk8016F3F4 {
    /* 0x00 */ u8  pad00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8  pad06[0x10 - 0x06];
} Unk8016F3F4;

extern Unk8016E370 D_8016E370[];
extern Unk8016F3F8 D_8016F3F8[];
extern Unk80170F4C *D_80170F4C;
extern Unk8016F3F4 *D_8016F3F4;
extern u8 *D_8016F3D4;

extern s16 func_80124248(u8, u8, s8, u8, s32);

void func_80125CE8(u8 arg0) {
    Unk8016F3F8 *sp;
    Unk8016E370 *e;
    Unk8016F3F4 *q;
    s16 ret;
    u8 i;

    sp = D_8016F3F8;
    sp += arg0;
    D_80170F4C->unk0A = D_8016F3D4[sp->unk0C + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370[i];
        if (e->unk04 == (sp->unk00 & 0xF) && e->unk22 == sp->unk20 &&
            e->unk06 == arg0 && e->unk00 == 1) {
            ret = func_80124248(e->unk40, e->unk02, e->unk36,
                                D_80170F4C->unk0A, e->unk3A);
            q = D_8016F3F4;
            q += i;
            q->unk04 = ret;
            e->unk38 = D_8016F3D4[sp->unk0C + 1];
        }
    }
    sp->unk0C += 2;
}
