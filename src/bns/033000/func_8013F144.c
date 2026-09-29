#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    /* 0x24 */ u16 unk24;
    char pad26[2];
    /* 0x28 */ u16 unk28;
    char pad2A[2];
    /* 0x2C */ u16 unk2C;
    char pad2E[0x94 - 0x2E];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ u16 unk9A;
    /* 0x9C */ u16 unk9C;
    /* 0x9E */ u16 unk9E;
    char padA0[6];
    /* 0xA6 */ s16 unkA6;
    char padA8[2];
    /* 0xAA */ s16 unkAA;
} Entity;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_800465A4(s32);
extern void func_80055544(Entity *, s16 *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013F144(Entity *arg0) {
    s32 temp;
    s16 z;
    s32 dist;

    arg0->unkAA = (arg0->unkAA + 0xB) % 0x1000;
    temp = (func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12;
    arg0->unk94 = arg0->unk9A + temp - arg0->unk24;
    arg0->unk98 = arg0->unk9E + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12) - arg0->unk2C;
    z = arg0->unk9C + 0x1F4 - arg0->unk28;
    arg0->unk96 = z;
    dist = func_800465A4(arg0->unk94 * arg0->unk94 + arg0->unk98 * arg0->unk98 + z * z);
    if (dist >= 0x15) {
        dist = 0x14;
    }
    func_80055544(arg0, &arg0->unk94, dist, 0);
    Obj_ApplyVelocity_80055510(arg0);
}
