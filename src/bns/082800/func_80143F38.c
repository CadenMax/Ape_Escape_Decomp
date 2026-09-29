#include "ctx.h"

typedef struct Actor {
    s32 unk00[5];
    s32 unk14;
    s32 unk18[3];
    s32 x;
    s32 y;
    s32 z;
    s32 unk30[12];
    s32 unk60[6];
    s16 sx;
    s16 sy;
    s16 sz;
} Actor;

typedef struct HwStruct {
    u16 unk00[5];
    u16 unk0A;
    s16 unk0C[2];
    s16 unk10;
} HwStruct;

typedef struct GameState {
    s32 unk00;
    s32 unk04;
    s32 unk08;
} GameState;

extern Actor *D_800B4E84;
extern GameState D_800EC410;
extern SVECTOR D_800F4BF0[3];
extern s32 D_800E7DC0;

extern s32 func_80043420(s32, s32, s32);
extern s32 func_80079858(s32, s32, s32);
extern void func_80014824(void *, s32);
extern s32 func_8002FB70(s32);
extern void func_80015524(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(s32, void *, Actor *);

void func_80143F38(void) {
    Actor *actor;
    s32 ground;
    s32 base;
    s32 newY;
    s32 savedY;
    HwStruct *hw;

    actor = D_800B4E84;
    ground = (s16) func_80043420(actor->x, actor->y, actor->z);
    if (((func_80079858(actor->x, actor->y, actor->z) & 0xFFFF) >> 12) == 1) {
        hw = (HwStruct *) 0x1F8003D4;
        base = (s16) hw->unk0A - hw->unk10;
        if ((actor->y - base) < 0x21) {
            newY = base + 0x20;
        } else {
            newY = actor->y - 0xC;
        }
        actor->y = newY;
        actor->sx = actor->x;
        actor->sy = actor->y;
        actor->sz = actor->z;
    } else if (actor->y >= ground) {
        actor->x = actor->sx;
        actor->y = actor->sy;
        actor->z = actor->sz;
    }
    func_80014824(actor->unk60, actor->unk14);
    savedY = actor->y;
    actor->y += func_8002FB70(D_800EC410.unk00 << 6) >> 9;
    D_800F4BF0[0].vx = 0;
    D_800F4BF0[0].vy = 0x800;
    D_800F4BF0[0].vz = 0;
    D_800F4BF0[1].vx = 0x400;
    D_800F4BF0[1].vy = 0;
    D_800F4BF0[1].vz = -0x480;
    D_800F4BF0[2].vx = 0x400;
    D_800F4BF0[2].vy = 0;
    D_800F4BF0[2].vz = -0x380;
    func_80015524(actor, 1);
    Model_ProjectVerts_80016A80(actor);
    Model_Draw_80017CF4(D_800EC410.unk08, &D_800E7DC0, actor);
    actor->y = savedY;
}
