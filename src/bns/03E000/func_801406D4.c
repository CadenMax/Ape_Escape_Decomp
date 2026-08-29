#include "ctx.h"

typedef struct Obj38 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 pad12[9];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 pad2A[4];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
} Obj38;

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 pad0C[5];
    /* 0x16 */ s16 unk16;
} Actor;

extern u8 D_800EC410[];
extern s16 func_80092404(Actor *, Obj38 *);

s32 func_801406D4(Actor *arg0) {
    Obj38 *obj;
    u8 *base;

    base = D_800EC410;
    obj = *(Obj38 **)(base + 0x8214) + arg0->unk4;
    obj->unk24 = obj->unk0;
    obj->unk26 = obj->unk2;
    obj->unk28 = obj->unk4;
    obj->unk32 = obj->unk6;
    obj->unk34 = obj->unk8;
    obj->unk36 = obj->unkA;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = arg0->unkA;
    obj->unk10 = func_80092404(arg0, obj);
    return 0;
}
