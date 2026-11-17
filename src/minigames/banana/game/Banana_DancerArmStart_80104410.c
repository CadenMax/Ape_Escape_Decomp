#include "ctx.h"
#include "banana.h"

typedef struct {
    s8 x, y;
} Pos;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
Pos D_80115E40_armPoses[] = {
    { 0 }, { 0, -91 }, { 91, -91 }, { 91, 0 }, { 91, 91 }, { 0, 91 }, { -91, 91 }, { -91, 0 }, { -91, -91 }, { 0 },
};
s16 D_80115E54_armAngles[] = { 0, -2048, 1536, 1024, 512, 0, -512, -1024, -1536, 0 };

void Banana_DancerArmStart_80104410(BananaDancer *o, s32 i, u8 dst, u8 mode, u8 dur) {
    switch (mode) {
    case BANANA_STEP_ARM_HOLD:
    case BANANA_STEP_ARM_MOVE:
        o->arm[i].state = BANANA_ARM_MOVE_LINE;
        o->arm[i].count = dur;
        o->arm[i].dst = dst;
        o->arm[i].u.line.x = D_80115E40_armPoses[o->arm[i].cur].x;
        o->arm[i].u.line.y = D_80115E40_armPoses[o->arm[i].cur].y;
        o->arm[i].u.line.tx = D_80115E40_armPoses[dst].x;
        o->arm[i].u.line.ty = D_80115E40_armPoses[dst].y;
        o->arm[i].u.line.dx = (D_80115E40_armPoses[dst].x - o->arm[i].u.line.x) / dur;
        o->arm[i].u.line.dy = (D_80115E40_armPoses[dst].y - o->arm[i].u.line.y) / dur;
        break;
    case BANANA_STEP_ARM_TURN_CCW:
    case BANANA_STEP_ARM_TURN_CW:
        if (dst == 0) {
            o->arm[i].state = BANANA_ARM_MOVE_IDLE;
            break;
        }

        o->arm[i].state = BANANA_ARM_MOVE_TURN;
        o->arm[i].count = dur;
        o->arm[i].dst = dst;
        o->arm[i].u.turn.ang = D_80115E54_armAngles[o->arm[i].cur];
        o->arm[i].u.turn.ang0 = D_80115E54_armAngles[dst];

        if (mode == BANANA_STEP_ARM_TURN_CCW) {
            o->arm[i].u.turn.step = Banana_DancerArmRotStep_801045F0(o, i, 0x200);
        } else {
            o->arm[i].u.turn.step = Banana_DancerArmRotStep_801045F0(o, i, -0x200);
        }
        break;
    }
}
