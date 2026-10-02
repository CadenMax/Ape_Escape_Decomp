#include "ctx.h"

typedef struct {
    s32 obj;                            // collision shape (Collision_AllocShape) while Spike or the RC car is near
    s16 x;                              // x
    s16 y;                              // y
    s16 z;                              // z
    u8 type;                            // item type (ITEM_*); 0 = free slot
    u8 rotY;                            // Y rotation, << 6 in the draw
    s16 vx;                             // vx
    s16 vy;                             // vy
    s16 vz;                             // vz
    u8 pad12[2];
    u8 state;                           // state
    u8 age;                             // frames since spawn
    u8 unk16;
    u8 timer;                           // counts down from 0xF0 in state 1; the item is removed at 0 (Items_Update_80083D88)
} Struct800BF060;

extern Struct800BF060 D_800BF060_items[];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void Items_Spawn_80083914(u8 type, SVECTOR *pos, s32 mode, s32 slot) {
    Struct800BF060 *e;
    s32 i;

    i = 0x1F;
    e = D_800BF060_items;
    for (; i >= 0; i--, e++) {
        if (slot >= 0) {
            e = &D_800BF060_items[slot];
        } else if (e->type != 0) {
            continue;
        }
        e->type = type;
        e->age = 0;
        e->obj = 0;
        e->rotY = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F;
        e->state = 0;
        e->timer = 0;
        switch (mode) {
        case 0:
        default:
            e->x = pos->vx;
            e->y = pos->vy;
            e->z = pos->vz;
            e->vz = 0;
            e->vy = 0;
            e->vx = 0;
            e->state = 1;
            break;
        case 1:
            e->x = pos->vx + func_8002FC40(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0) / 16;
            e->y = pos->vy;
            e->z = pos->vz + func_8002FB70(((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 4) & 0xFF0) / 16;
            e->vy = 0xC;
            e->vz = 0;
            e->vx = 0;
            break;
        case 2:
            e->x = pos->vx;
            e->y = pos->vy;
            e->z = pos->vz;
            e->vz = 0;
            e->vx = 0;
            e->vy = -0x3E;
            break;
        case 3:
            e->x = pos->vx;
            e->y = pos->vy;
            e->z = pos->vz;
            e->vx = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) - 0x10;
            e->vz = (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 0x1F) - 0x10;
            e->vy = -0x1F - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F);
            break;
        }
        return;
    }
}
