#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ union { u16 h; s32 w; } unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 pad2E[0x44 - 0x2E];
    /* 0x44 */ u16 unk44;
    /* 0x46 */ u8 pad46[0x60 - 0x46];
    /* 0x60 */ s16 unk60[3];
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
    /* 0xE0 */ union { s32 w; struct { u16 lo; u16 hi; } h; } unkE0;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void func_80030200(s16 *, s16 *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern s32 func_80056C78(Entity *, s32, s32, s32);
extern void func_8013DCD0(Entity *);

void func_8013DE8C(Entity *e) {
    s16 *v;

    if (func_8005830C(e, 0) == 6) {
        Obj_PlaySE_80055424(e, 0x5F);
        goto kill;
    }
    if (e->unkE0.h.hi & 1) {
        func_80056DE4(e, 0x53, 0x37, 0);
    }
    if (func_80055738(e, e->unkBC, e->unkBE, e->unkC0, (s32) (e->unkA8 << 16) >> 19) != 0) {
        func_8013DCD0(e);
    } else {
        e->unk60[0] = e->unk94;
        v = &e->unk60[0];
        v[1] = e->unk96;
        v[2] = e->unk98;
        e->unkE0.w = (e->unkE0.w & 0xFF3FFFFF) | 0x800000;
        func_80030200(v, v);
        Obj_ApplyVelocity_80055510(e);
        e->unkB4 = func_80058240(e, (s16) (e->unk44 + 0x32), e->unk24, (s16) (e->unk28.h - 0x1E), e->unk2C, 0x401, 0x103);
    }
    if ((s16) func_80056C78(e, 0, 0, 0) < e->unk28.w) {
    kill:
        func_8013DCD0(e);
    }
}
