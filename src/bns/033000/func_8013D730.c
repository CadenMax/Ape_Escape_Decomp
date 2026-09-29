#include "ctx.h"

typedef struct Node {
    u16 x;
    u16 unk2;
    u16 y;
    u16 unk6;
} Node;

typedef struct Actor {
    u8 pad00[0x24];
    u16 x;
    u8 pad26[0x2C - 0x26];
    u16 y;
    u8 pad2E[0x8E - 0x2E];
    u8 nodeIdx;
    u8 pad8F[1];
    Node *nodes;
    u8 pad94[0xB0 - 0x94];
    s16 unkB0;
} Actor;

extern void Obj_TurnToward_8005687C(Actor *, s32, s32, s32, s32);

void func_8013D730(Actor *actor, s32 arg1) {
    Node *node;

    node = &actor->nodes[actor->nodeIdx];
    if (arg1 != 0) {
        Obj_TurnToward_8005687C(actor, (s16)(actor->x - node->x), (s16)(actor->y - node->y), 0, actor->unkB0);
    } else {
        Obj_TurnToward_8005687C(actor, (s16)(node->x - actor->x), (s16)(node->y - actor->y), 0, actor->unkB0);
    }
}
