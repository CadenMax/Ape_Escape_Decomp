#include "ctx.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5[6];
} SubA;

typedef struct {
    u8 unk0[5];
    s16 unk6[3];
    u8 unkC;
} SubB;

typedef struct {
    u8 pad0[0x210];
    SubB unk210[2];
    SubA unk22C[2];
    u8 pad242;
    u8 unk243;
    u8 pad244;
    u8 unk245;
    u8 pad246;
    u8 unk247;
    u8 unk248;
    u8 unk249;
} Obj;

extern u8 D_80118CC8_bobFrame;

void Banana_DancerReset_801026C0(Obj *obj) {
    s32 i;

    obj->unk248 = 0;
    obj->unk249 = 0;
    D_80118CC8_bobFrame = 0;
    obj->unk243 = 0;
    obj->unk245 = 0;
    obj->unk247 = 0;
    for (i = 0; i < 2; i++) {
        obj->unk22C[i].unk0[0] = 0;
        obj->unk22C[i].unk0[1] = 0;
        obj->unk22C[i].unk0[2] = 0;
        obj->unk22C[i].unk0[3] = 0;
        obj->unk22C[i].unk4 = 2;
        obj->unk22C[i].unk5[0] = 0;
        obj->unk22C[i].unk5[1] = 0;
        obj->unk22C[i].unk5[2] = 0;
        obj->unk22C[i].unk5[3] = 0;
        obj->unk22C[i].unk5[4] = 0;
        obj->unk22C[i].unk5[5] = 0;
        obj->unk210[i].unk0[0] = 0;
        obj->unk210[i].unk0[1] = 0;
        obj->unk210[i].unk0[2] = 0;
        obj->unk210[i].unk0[3] = 0;
        obj->unk210[i].unk0[4] = 0;
        obj->unk210[i].unk6[0] = 0;
        obj->unk210[i].unk6[1] = 0;
        obj->unk210[i].unk6[2] = 0;
        obj->unk210[i].unkC = 0;
    }
}
