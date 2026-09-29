#include "ctx.h"

typedef union U28 {
    u16 h;
    s32 w;
} U28;

typedef union UE0 {
    u32 w;
    u16 h[2];
} UE0;

typedef struct Entity {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    U28 unk28;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x14];
    u16 unk44;
    u8 pad46[0x1A];
    SVECTOR unk60;
    u8 pad68[0x2C];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    u16 unk9A;
    u8 pad9C[0xC];
    u16 unkA8;
    u8 padAA[0xA];
    s32 unkB4;
    u8 padB8[4];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    u8 padC2[0x1E];
    UE0 unkE0;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void func_80140228(Entity *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern s16 func_80056C78(Entity *, s32, s32, s32);

void func_801403E4(Entity *arg0) {
    SVECTOR *sp;

    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        func_80140228(arg0);
        return;
    }
    if (arg0->unkE0.h[1] & 1) {
        func_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (func_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s16)arg0->unkA8 >> 3) != 0) {
        func_80140228(arg0);
    } else {
        arg0->unk60.vx = arg0->unk94;
        sp = &arg0->unk60;
        sp->vy = arg0->unk96;
        sp->vz = arg0->unk98;
        arg0->unkE0.w = (arg0->unkE0.w & 0xFF3FFFFF) | 0x800000;
        func_80030200(sp, sp);
        Obj_ApplyVelocity_80055510(arg0);
        arg0->unkB4 = func_80058240(arg0, (s16)(arg0->unk44 + 0x32), arg0->unk24, (s16)(arg0->unk28.h - 0x1E), arg0->unk2C, 0x401, 0x103);
    }
    if (func_80056C78(arg0, 0, 0, 0) < arg0->unk28.w) {
        func_80140228(arg0);
    }
}
