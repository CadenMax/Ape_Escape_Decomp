#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    s16 ang0;
    s16 ang;
    s16 step;
    s8 count;
    u8 padD;
} Swing;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[5];
} Blink;

typedef struct {
    u8 pad0[0x210];
    Swing swing[2];
    Blink blink[2];
} Obj;

extern s32 func_8010D960(s32);
extern s32 func_8010D890(s32);

void Banana_DancerArmRotate_80104DD4(Obj *o, s32 i) {
    s16 a;

    if (--o->swing[i].count <= 0) {
        o->swing[i].unk0 = 0;
        o->blink[i].unk1 = 1;
        o->blink[i].unk5 = 0;
        o->blink[i].unk4 = 2;
        o->swing[i].unk1 = o->swing[i].unk2;
        o->swing[i].ang = o->swing[i].ang0;
    } else {
        a = o->swing[i].ang + o->swing[i].step;
        if (o->swing[i].step >= 0) {
            if (a >= 0x800) {
                a -= 0x1000;
            } else if (a < -0x800) {
                a += 0x1000;
            }
        }
        o->swing[i].ang = a;
    }
    o->swing[i].unk4 = func_8010D960(o->swing[i].ang) * 91 / 4096;
    o->swing[i].unk3 = func_8010D890(o->swing[i].ang) * 91 / 4096;
}
