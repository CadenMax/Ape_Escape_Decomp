#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s8 unk10[0x16];
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s8 unk28[0x10];
} Entity;

typedef struct Slot {
    /* 0x00 */ s8 unk0[0x12];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s8 unk14[0xC];
} Slot;

typedef struct Cmd {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10[3];
    /* 0x16 */ s16 unk16;
} Cmd;

extern Entity *D_800EC410[];
extern Slot *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Entity *);
extern void Sound_StopSE_80088144(s32, s32);
extern s32 func_800879B8(s32, s32);
extern void func_80094C4C(s32, Entity *, s16 *);

s32 func_80143E54(Cmd *arg0) {
    Entity *ent;
    s16 mode;

    ent = &D_800EC410[0x2085][arg0->unk4];
    mode = arg0->unk2;
    if (mode == 1) {
        goto case1;
    }
    if (mode < 2) {
        goto ret;
    }
    if (mode == 2) {
        goto case2;
    }
    goto ret;

case1:
    ent->unk2 -= arg0->unkC;
    if (ent->unk2 < ent->unk26 + arg0->unkA) {
        ent->unk2 = ent->unk26 + arg0->unkA;
        if (arg0->unk16 >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->unk16);
            arg0->unk16 = -1;
        }
        goto tail;
    }
    goto shared;

case2:
    ent->unk2 += arg0->unkE;
    if (ent->unk26 < ent->unk2) {
        ent->unk2 = ent->unk26;
        if (arg0->unk16 >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->unk16);
            arg0->unk16 = -1;
        }
        goto tail;
    }

shared:
    if (arg0->unk16 < 0) {
        arg0->unk16 = func_800879B8(0, 0xC1);
    }

tail:
    if (ent->unkE >= 0) {
        D_800B4E24[ent->unkE].unk12 = ent->unk2;
    }
    if (arg0->unk8 >= 0) {
        func_80094C4C(arg0->unk8, ent, arg0->unk10);
    }

ret:
    return 0;
}
