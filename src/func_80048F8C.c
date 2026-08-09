#include "ctx.h"

typedef struct Unk48F8C {
    s8 unk0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk48F8C;

typedef struct Scratch {
    s8 unk0[0x18];
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
} Scratch;

typedef struct Vec3u16 {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

extern void func_80030200(Vec3u16 *arg0, Vec3u16 *arg1);
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);

void func_80048F8C(Unk48F8C *arg0) {
    Scratch *sc;
    Vec3u16 sp;
    s32 temp;
    s32 val;

    sc = (Scratch *) 0x1F800000;
    sp.x = sc->unk18 - arg0->unkA;
    sp.y = arg0->unkC;
    sp.z = sc->unk1C - arg0->unkE;
    func_80030200(&sp, &sp);
    temp = func_80043420(arg0->unkA + ((s16) sp.x >> 5), arg0->unkC, arg0->unkE + ((s16) sp.z >> 5));
    val = temp - 0x80;
    if (val < arg0->unkC && arg0->unkC < temp + 0x110) {
        if ((s16) sc->unk1A < temp + 0x100) {
            arg0->unkC = val;
        }
        if (arg0->unkC < (s16) sc->unk1A - 0x400) {
            arg0->unkC = sc->unk1A - 0x400;
        }
    }
}
