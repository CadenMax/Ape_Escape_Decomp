#include "ctx.h"

typedef struct EntityA {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} EntityA;

typedef struct EntityB {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C[0xB];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
} EntityB;

typedef struct Globals {
    /* 0x0000 */ u8 unk0[0x8214];
    /* 0x8214 */ EntityB *unk8214;
    /* 0x8218 */ u8 unk8218[0x10];
    /* 0x8228 */ EntityA *unk8228;
} Globals;

extern Globals D_800EC410;

extern void func_80143E94(EntityB *, EntityA *);

s32 func_80143BF8(EntityA *arg0) {
    EntityB *temp_a2;
    EntityA *temp_b;
    s16 temp_v1;

    temp_a2 = &D_800EC410.unk8214[arg0->unk4];
    temp_a2->unk18 = (temp_a2->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk12 = 0;
    arg0->unk14 = -1;
    arg0->unk6 = arg0->unk10;
    temp_a2->unk32 = temp_a2->unk6;
    temp_a2->unk34 = temp_a2->unk8;
    temp_a2->unk36 = temp_a2->unkA;
    temp_v1 = arg0->unkA;
    if (temp_v1 >= 0) {
        temp_b = D_800EC410.unk8228 + temp_v1;
        temp_b->unk6 = 0x1000;
    }
    if (temp_a2->unkE >= 0) {
        func_80143E94(temp_a2, arg0);
    }
    return 0;
}
