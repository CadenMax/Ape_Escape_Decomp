#include "ctx.h"

typedef struct UnkA {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
} UnkA;

typedef struct UnkB {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} UnkB;

typedef struct Packed {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} Packed;

typedef struct MainStruct {
    /* 0x00 */ UnkA *unk0;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ UnkB *unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ Packed *unk18;
    /* 0x1C */ s32 unk1C[16];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u16 unk5E;
} MainStruct;

extern SVECTOR D_800F4BF0_boneAngles[];

void Anim_DecodeFrame_80014D90(MainStruct *anim) {
    Packed *p;
    s32 i;
    u16 count;

    count = anim->unk0->unk4;
    p = anim->unk18 + (count + 2) * anim->unk5C;
    for (i = 0; i < count; i++) {
        D_800F4BF0_boneAngles[i].vx = p[i + 2].x * 4;
        D_800F4BF0_boneAngles[i].vy = p[i + 2].y * 4;
        D_800F4BF0_boneAngles[i].vz = p[i + 2].z * 4;
    }
    anim->unk0C->unk4 = p[1].x;
    anim->unk0C->unk8 = p[1].z;
    anim->unk0C->unk6 = p[1].y;
}
