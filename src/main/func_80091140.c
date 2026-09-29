#include "ctx.h"

typedef struct UnkEnt80091140 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC[6];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A[15];
} UnkEnt80091140; /* size 0x38 */

typedef struct UnkA80091140 {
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
} UnkA80091140;

typedef struct Vec3s80091140 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s80091140;

typedef struct Unk800EC410 {
    /* 0x0000 */ u8 unk0[0x812E];
    /* 0x812E */ u16 unk812E;
    /* 0x8130 */ u8 unk8130[0x8214 - 0x8130];
    /* 0x8214 */ UnkEnt80091140 *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern s32 Stage_IsTimed_80097758(void);
extern s16 func_8007174C(s16, Vec3s80091140 *, s16);

s32 func_80091140(UnkA80091140 *arg0) {
    Vec3s80091140 sp10;
    UnkEnt80091140 *ent;

    ent = &D_800EC410.unk8214[arg0->unk4];
    ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
    if (Stage_IsTimed_80097758() != 0) {
        arg0->unk2 = 2;
        ent->unk18 |= 0x8000;
    } else {
        ent->unkA = 0x50;
        ent->unk6 = 0x50;
        ent->unk8 = 0x100;
        sp10.x = ent->unk0;
        sp10.y = ent->unk2;
        sp10.z = ent->unk4;
        arg0->unk14 = func_8007174C(arg0->unkA, &sp10, arg0->unkC);
        arg0->unk6 = 0;
        if (((u32) (D_800EC410.unk812E - 0x5C) < 7U) || (arg0->unk8 == 0)) {
            arg0->unk2 = 0;
        } else {
            arg0->unk2 = 1;
        }
        arg0->unk10 = 0;
    }
    return 0;
}
