#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x44 - 0x2E];
    u16 unk44;
    u8 pad46[0x60 - 0x46];
    SVECTOR unk60;
    u8 pad68[0x94 - 0x68];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    u8 pad9A[0xA8 - 0x9A];
    u16 unkA8;
    u8 padAA[0xB4 - 0xAA];
    s32 unkB4;
    u8 padB8[0xBC - 0xB8];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    u8 padC2[0xE0 - 0xC2];
    u16 unkE0;
    u16 unkE2;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void func_8013DC88(Entity *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern s16 func_80056C78(Entity *, s32, s32, s32);

void func_8013DE44(Entity *arg0) {
    SVECTOR *vec;

    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        func_8013DC88(arg0);
        return;
    }
    if (arg0->unkE2 & 1) {
        func_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (func_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s32) (arg0->unkA8 << 0x10) >> 0x13) != 0) {
        func_8013DC88(arg0);
    } else {
        arg0->unk60.vx = arg0->unk94;
        vec = &arg0->unk60;
        vec->vy = arg0->unk96;
        vec->vz = arg0->unk98;
        *(s32 *) &arg0->unkE0 = (*(s32 *) &arg0->unkE0 & 0xFF3FFFFF) | 0x800000;
        func_80030200(vec, vec);
        Obj_ApplyVelocity_80055510(arg0);
        arg0->unkB4 = func_80058240(arg0, (s16) (arg0->unk44 + 0x32), arg0->unk24, (s16) (arg0->unk28 - 0x1E), arg0->unk2C, 0x401, 0x103);
    }
    if (func_80056C78(arg0, 0, 0, 0) < *(s32 *) &arg0->unk28) {
        func_8013DC88(arg0);
    }
}
