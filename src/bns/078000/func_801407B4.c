#include "ctx.h"

typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

typedef struct Sub70 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[0x12];
    /* 0x18 */ u16 unk18;
} Sub70;

typedef struct MainObj {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x30];
    /* 0x60 */ Bytes8 unk60;
    /* 0x68 */ s16 unk68;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ u8 pad6E[2];
    /* 0x70 */ Sub70 *unk70;
    /* 0x74 */ u8 pad74[4];
    /* 0x78 */ u16 unk78;
    /* 0x7A */ u16 unk7A;
    /* 0x7C */ u16 unk7C;
    /* 0x7E */ u8 pad7E[2];
    /* 0x80 */ Bytes8 unk80;
    /* 0x88 */ u8 pad88[6];
    /* 0x8E */ u8 unk8E;
} MainObj;

extern MainObj *D_800B4E84;

void func_801407B4(void) {
    MainObj *p;

    p = D_800B4E84;
    p->unk24 = p->unk70->unk0 = p->unk78;
    p->unk28 = p->unk70->unk2 = p->unk7A;
    p->unk2C = p->unk70->unk4 = p->unk7C;
    p->unk70->unk18 &= 0x7FFF;
    p->unk60 = p->unk80;
    p->unk6A = 0x1000;
    p->unk68 = 0;
    p->unk6C = 0;
    p->unk8E = 6;
}
