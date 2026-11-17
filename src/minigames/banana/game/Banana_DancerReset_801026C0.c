#include "ctx.h"
#include "banana.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
u8 D_80118CC8_bobFrame = 0;

void Banana_DancerReset_801026C0(BananaDancer *obj) {
    s32 i;

    obj->move = 0;
    obj->bounceState = BANANA_BOUNCE_WAIT;
    D_80118CC8_bobFrame = 0;
    obj->jumpMode = BANANA_JUMP_IDLE;
    obj->lift[0].mode = BANANA_LIFT_IDLE;
    obj->lift[1].mode = BANANA_LIFT_IDLE;

    for (i = 0; i < 2; i++) {
        obj->input[i].prev = 0;
        obj->input[i].state = BANANA_ARM_INPUT_IDLE;
        obj->input[i].dir = 0;
        obj->input[i].dir2 = 0;
        obj->input[i].cnt = 2;
        obj->input[i].timer = 0;
        obj->input[i].jx = 0;
        obj->input[i].jy = 0;
        obj->input[i].x = 0;
        obj->input[i].y = 0;
        obj->input[i].flag = 0;
        obj->arm[i].state = BANANA_ARM_MOVE_IDLE;
        obj->arm[i].cur = 0;
        obj->arm[i].dst = 0;
        obj->arm[i].posX = 0;
        obj->arm[i].posY = 0;
        obj->arm[i].u.turn.ang0 = 0;
        obj->arm[i].u.turn.ang = 0;
        obj->arm[i].u.turn.step = 0;
        obj->arm[i].count = 0;
    }
}
