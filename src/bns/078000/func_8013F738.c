#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
} Entity;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

extern Cam D_800EC2A0_player;

extern s32 func_80046638(s32, s32, s32);
extern void func_80056258(Entity *, s32, s32, s32, s32);

void func_8013F738(Entity *arg0) {
    s32 angle;
    s16 var;
    s32 t;

    angle = func_80046638(D_800EC2A0_player.unk24 - arg0->unk9A, 0, D_800EC2A0_player.unk2C - arg0->unk9E);
    if ((arg0->unkA6 + 0x600) < angle) {
        var = 8;
    } else if (angle < arg0->unkA6) {
        var = 0x20;
    } else {
        t = 0x600 - angle;
        var = (t / 64) + 8;
    }
    func_80056258(arg0, arg0->unk9A, arg0->unk9E, arg0->unkA6, var);
}
