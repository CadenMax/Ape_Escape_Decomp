#include "ctx.h"

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 pad[5];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Obj;

typedef struct Thing {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Thing;

typedef struct Cam {
    s32 pad[9];
    s32 x;
    s32 pad2;
    s32 z;
} Cam;

extern Cam D_800EC2A0_player;

extern Obj *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

void func_8013D708(Thing *arg0, s32 arg1, s16 arg2) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.x - arg0->x;
    dz = D_800EC2A0_player.z - arg0->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        arg0->obj = 0;
        return;
    }
    obj = func_80072280();
    arg0->obj = obj;
    if (obj != 0) {
        arg0->obj->x = arg0->x;
        arg0->obj->y = arg0->y;
        arg0->obj->z = arg0->z;
        arg0->obj->unk20 = arg2;
        arg0->obj->unk24 = 1;
        arg0->obj->unk26 = 0x200;
        Collision_Set_80071EA4(7, arg0->obj, arg1);
    }
}
