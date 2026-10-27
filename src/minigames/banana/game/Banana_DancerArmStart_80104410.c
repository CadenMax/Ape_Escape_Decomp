#include "ctx.h"
#include "banana.h"

typedef struct {
    s8 x, y;
} Pos;

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern Pos D_80115E40_armPoses[];
extern s16 D_80115E54_armAngles[];

void Banana_DancerArmStart_80104410(BananaDancer *o, s32 i, u8 dst, u8 mode, u8 dur) {
    switch (mode) {
    case 0:
    case 1:
        o->arm[i].state = 1;
        o->arm[i].count = dur;
        o->arm[i].dst = dst;
        o->arm[i].u.line.x = D_80115E40_armPoses[o->arm[i].cur].x;
        o->arm[i].u.line.y = D_80115E40_armPoses[o->arm[i].cur].y;
        o->arm[i].u.line.tx = D_80115E40_armPoses[dst].x;
        o->arm[i].u.line.ty = D_80115E40_armPoses[dst].y;
        o->arm[i].u.line.dx = (D_80115E40_armPoses[dst].x - o->arm[i].u.line.x) / dur;
        o->arm[i].u.line.dy = (D_80115E40_armPoses[dst].y - o->arm[i].u.line.y) / dur;
        break;
    case 2:
    case 3:
        if (dst == 0) {
            o->arm[i].state = 0;
            break;
        }

        o->arm[i].state = 2;
        o->arm[i].count = dur;
        o->arm[i].dst = dst;
        o->arm[i].u.turn.ang = D_80115E54_armAngles[o->arm[i].cur];
        o->arm[i].u.turn.ang0 = D_80115E54_armAngles[dst];

        if (mode == 2) {
            o->arm[i].u.turn.step = Banana_DancerArmRotStep_801045F0(o, i, 0x200);
        } else {
            o->arm[i].u.turn.step = Banana_DancerArmRotStep_801045F0(o, i, -0x200);
        }
        break;
    }
}
