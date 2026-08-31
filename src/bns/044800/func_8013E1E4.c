#include "ctx.h"

typedef struct Obj {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8  padC[0x4];
    s16 unk10;
    u8  pad12[0x12];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8  pad2A[0x8];
    u16 unk32;
    u16 unk34;
    u16 unk36;
} Obj;

typedef struct Arg {
    u8  pad0[0x2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8  pad8[0x2];
    u16 unkA;
    u8  padC[0xA];
    u16 unk16;
} Arg;

extern u8 D_800EC410[];
extern s32 func_80092404(Arg *, Obj *);

s32 func_8013E1E4(Arg *arg0) {
    Obj *obj;
    u8 *base;

    base = D_800EC410;
    obj = *(Obj **)(base + 0x8214) + arg0->unk4;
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
