#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct P2 {
    s16 x;
    s16 y;
} P2;

typedef struct Trig {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Trig;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 pushed
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // set to 0x1E at a push; state 1 counts it below 0 (31 frames) before it can push again
    s16 axis;                           // push axis: 1 = z, else x (Mechanism_PushDirInBox)
} Obj;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern s32 rsin(s32);
extern s32 rcos(s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 Mechanism_PushDirInBox_80093928(s32, RoomObj *, SVECTOR *);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);

// Was Bumper_Init. In game (in-game check 2026-10-08) the paired update (func_80093868 below) carries Spike
// along through its box at about twice walking speed with the stick released (in the stub run he stops), so
// the object pushes, it does not bounce him back.
s32 PushBox_Init_80093820(Obj *o) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[o->roomObj];
    e->flags |= 0x8000;
    o->state = 0;
    o->timer = 0;
    return 0;
}

s32 func_80093868(Obj *o) {
    RoomObj *e;
    SVECTOR v;

    e = &D_800EC410_game.roomObjs[o->roomObj];

    switch (o->state) {
    case 0:
        if (Mechanism_PushDirInBox_80093928(o->axis, e, &v) != 0) {
            o->state = 1;
            o->timer = 0x1E;
            Player_SetPush_80066F4C(&v, 0x1E);
        }
        break;
    case 1:
        if (--o->timer < 0) {
            o->state = 0;
        }
        break;
    }

    return 0;
}
