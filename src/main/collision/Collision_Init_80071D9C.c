#include "ctx.h"
#include "collision.h"
#include "game.h"

typedef struct {
    unsigned char data[0x38];
} Effect;

typedef struct {
    short field0, field2;
    int field4;
    short field8, fieldA;
} Slot;

extern CollisionNode *D_800B21B8_collisionHead, *D_800B21BC_collisionTail;
extern CollisionNode D_800BBE60_collisionNodes[];
extern Effect D_800BD260_hitShapes[];
extern short D_800BEE60_hitShapeUsed[];
extern Slot D_800BEF60_collisionMemo[];
extern Game D_800EC410_game;
extern int Collision_ClearShape_800722EC(Effect *);

int Collision_Init_80071D9C(void)
{
    int i = 0;
    D_800B21B8_collisionHead = 0;
    D_800B21BC_collisionTail = 0;
    for (; i < 256; i++) {
        D_800BBE60_collisionNodes[i].type = -1;
        D_800BBE60_collisionNodes[i].id = -1;
        D_800BBE60_collisionNodes[i].shape = 0;
        D_800BBE60_collisionNodes[i].owner = 0;
        D_800BBE60_collisionNodes[i].next = 0;
        D_800BBE60_collisionNodes[i].prev = 0;
    }
    for (i = 0; i < 128; i++) {
        D_800BEE60_hitShapeUsed[i] = -1;
        Collision_ClearShape_800722EC(&D_800BD260_hitShapes[i]);
    }
    for (i = 0; i < 16; i++) {
        D_800BEF60_collisionMemo[i].field0 = -1;
        D_800BEF60_collisionMemo[i].field2 = 0;
        D_800BEF60_collisionMemo[i].field8 = 0;
        D_800BEF60_collisionMemo[i].field4 = 0;
    }
    D_800EC410_game.skipAreaFloor = D_800EC410_game.queryMode = 0;
    D_800EC410_game.floorIgnoreObj = -1;
    return 0;
}
