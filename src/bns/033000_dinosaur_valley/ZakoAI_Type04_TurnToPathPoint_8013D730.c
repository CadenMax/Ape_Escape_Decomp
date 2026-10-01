#include "ctx.h"
#include "zako.h"

typedef struct Node {
    u16 x;
    u16 unk2;
    u16 y;
    u16 unk6;
} Node;

extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);

void ZakoAI_Type04_TurnToPathPoint_8013D730(Zako *z, s32 away) {
    Node *node;

    node = &((Node *)z->path)[z->pathIdx];
    if (away != 0) {
        Obj_TurnToward_8005687C(z, (s16)(z->posX - node->x), (s16)(z->posZ - node->y), 0, z->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(z, (s16)(node->x - z->posX), (s16)(node->y - z->posZ), 0, z->turnSpeed);
    }
}
