#include "ctx.h"
#include "zako.h"

typedef struct Node {
    u16 x;
    u16 unk2;
    u16 y;
    u16 unk6;
} Node;

extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);

void ZakoAI_Type04_TurnToPathPoint_8013D730(Zako *actor, s32 arg1) {
    Node *node;

    node = &((Node *)actor->path)[actor->pathIdx];
    if (arg1 != 0) {
        Obj_TurnToward_8005687C(actor, (s16)(actor->posX - node->x), (s16)(actor->posZ - node->y), 0, actor->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(actor, (s16)(node->x - actor->posX), (s16)(node->y - actor->posZ), 0, actor->turnSpeed);
    }
}
