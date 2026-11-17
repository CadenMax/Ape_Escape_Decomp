#include "ctx.h"
#include "banana.h"

void Banana_DancerArmMove_80104F30(BananaDancer *o, s32 i) {
    if (--o->arm[i].count <= 0) {
        o->arm[i].state = BANANA_ARM_MOVE_IDLE;
        o->input[i].state = BANANA_ARM_INPUT_SHAKE;
        o->input[i].timer = 0;
        o->input[i].cnt = 2;
        o->arm[i].cur = o->arm[i].dst;
        o->arm[i].u.line.x = o->arm[i].u.line.tx;
        o->arm[i].u.line.y = o->arm[i].u.line.ty;
    } else {
        o->arm[i].u.line.x += o->arm[i].u.line.dx;
        o->arm[i].u.line.y += o->arm[i].u.line.dy;
    }

    o->arm[i].posX = o->arm[i].u.line.x;
    o->arm[i].posY = o->arm[i].u.line.y;
}

// returns the dancer's move (+0x248)
s32 Banana_DancerGetMove_80104FEC(BananaDancer *o) {
    return o->move;
}

BananaArmInput *Banana_DancerGetInput_80104FF8(BananaDancer *o, s32 i) {
    return &o->input[i];
}
