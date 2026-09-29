#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 pad2E[0x44 - 0x2E];
    /* 0x44 */ u16 unk44;
    /* 0x46 */ u8 pad46[0x60 - 0x46];
    /* 0x60 */ u16 unk60;
    /* 0x62 */ u16 unk62;
    /* 0x64 */ u16 unk64;
    /* 0x66 */ u8 pad66[0x94 - 0x66];
    /* 0x94 */ u16 unk94;
    /* 0x96 */ u16 unk96;
    /* 0x98 */ u16 unk98;
    /* 0x9A */ u8 pad9A[0xA8 - 0x9A];
    /* 0xA8 */ u16 unkA8;
    /* 0xAA */ u8 padAA[0xB4 - 0xAA];
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ u8 padB8[0xBC - 0xB8];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ u8 padC2[0xE0 - 0xC2];
    /* 0xE0 */ s32 unkE0;
    /* 0xE4 */ u16 unkE4;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void func_8013DDAC(Entity *);
extern void func_80030200(u16 *, u16 *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern s32 func_80056C78(Entity *, s32, s32, s32);

void func_8013DF68(Entity *arg0) {
    u16 *vec;

    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        func_8013DDAC(arg0);
        return;
    }
    if (*(u16 *)((u8 *)arg0 + 0xE2) & 1) {
        func_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (func_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s32)(arg0->unkA8 << 0x10) >> 0x13) != 0) {
        func_8013DDAC(arg0);
    } else {
        arg0->unk60 = arg0->unk94;
        vec = &arg0->unk60;
        vec[1] = arg0->unk96;
        vec[2] = arg0->unk98;
        arg0->unkE0 = (arg0->unkE0 & 0xFF3FFFFF) | 0x800000;
        func_80030200(vec, vec);
        Obj_ApplyVelocity_80055510(arg0);
        arg0->unkB4 = func_80058240(arg0, (s16)(arg0->unk44 + 0x32), arg0->unk24, (s16)(arg0->unk28 - 0x1E), arg0->unk2C, 0x401, 0x103);
    }
    if ((s16)func_80056C78(arg0, 0, 0, 0) < *(s32 *)&arg0->unk28) {
        func_8013DDAC(arg0);
    }
}
