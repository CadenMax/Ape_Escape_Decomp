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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 Gimmick_PushDirInBox_80093928(s32, RoomObj *, SVECTOR *);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);

s32 Bumper_Init_80093820(Obj *o) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[o->unk4];
    e->flags |= 0x8000;
    o->unk2 = 0;
    o->unk6 = 0;
    return 0;
}

s32 func_80093868(Obj *o) {
    RoomObj *e;
    SVECTOR v;

    e = &D_800EC410_game.roomObjs[o->unk4];
    switch (o->unk2) {
    case 0:
        if (Gimmick_PushDirInBox_80093928(o->unk8, e, &v) != 0) {
            o->unk2 = 1;
            o->unk6 = 0x1E;
            Player_SetPush_80066F4C(&v, 0x1E);
        }
        break;
    case 1:
        if (--o->unk6 < 0) {
            o->unk2 = 0;
        }
        break;
    }
    return 0;
}
