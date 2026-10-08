#include "ctx.h"

typedef struct {
    u8 state;                           // 0 idle, 1 linear move, 2/3 turn (ArmStart Ent.state)
    u8 cur;                             // current pose index (ArmStart Ent.cur)
    u8 dst;                             // target pose index (ArmStart Ent.dst)
    u8 posX;                            // pom-pom offset X x4, output of the move
    u8 posY;                            // pom-pom offset Y x4, output of the move
    u8 unk5;
    u8 tx;                              // target X (ArmStart u.b.tx)
    u8 ty;                              // target Y (u.b.ty)
    u8 x;                               // interpolated X (u.b.x)
    u8 y;                               // interpolated Y (u.b.y)
    u8 dx;                              // X step per frame (u.b.dx)
    u8 dy;                              // Y step per frame (u.b.dy)
    s8 count;                           // frames left (ArmStart dur; ArmRotate/ArmUpdate call it count)
    u8 unkD;
} ArmMove;

typedef struct {
    u8 prev;                            // state before the shake (ArmInput Ent1.prev)
    u8 state;                           // arm input state, 1 = shake (Ent1.state)
    u8 dir;                             // stick direction 1-8 (Ent1.dir)
    u8 dir2;                            // direction when the state was entered (Ent1.dir2)
    u8 cnt;                             // shake flips left (Ent1.cnt)
    u8 timer;                           // frames to the next flip (Ent1.timer)
    u8 unk6[5];
} ArmInput;

typedef struct {
    u8 pad0[0x210];
    ArmMove fade[2];
    ArmInput blink[2];
    u8 pad242[0x248 - 0x242];
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
} Obj;

void Banana_DancerArmMove_80104F30(Obj *o, s32 i) {
    if (--o->fade[i].count <= 0) {
        o->fade[i].state = 0;
        o->blink[i].state = 1;
        o->blink[i].timer = 0;
        o->blink[i].cnt = 2;
        o->fade[i].cur = o->fade[i].dst;
        o->fade[i].x = o->fade[i].tx;
        o->fade[i].y = o->fade[i].ty;
    } else {
        o->fade[i].x += o->fade[i].dx;
        o->fade[i].y += o->fade[i].dy;
    }
    o->fade[i].posX = o->fade[i].x;
    o->fade[i].posY = o->fade[i].y;
}

// returns the dancer's move (+0x248)
s32 Banana_DancerGetMove_80104FEC(Obj *o) {
    return o->move;
}

ArmInput *func_80104FF8(Obj *o, s32 i) {
    return &o->blink[i];
}
