#include "ctx.h"
#include "player.h"

typedef struct {
    s16 type;                           // link node type: 3 = trigger letter (RoomObj_LinkTrigger), 5 = path switch
    s16 letter;                         // letter code: RoomObj_LinkTrigger_8008BA60 switches on 'A' (no-op), 'M', 'T', 'C', 'S', 'Z'; type 5 tests 'P' (0x50)
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    s16 next;                           // index of the next link node, < 0 = end of chain
} Node;

typedef struct {
    u8 pad0[0x18];
    u16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    u8 pad1A[0x38 - 0x1A];
} Thing;

typedef struct {
    u8 pad0[0xE];
    s16 next;                           // path node: index of the next node
} Elem;

typedef struct {
    u8 pad0[0x214];
    Thing *roomObjs;                    // Game.roomObjs (game.h:156)
    u8 pad218[4];
    Elem *pathNodes;                    // Game.pathNodes (game.h:158)
    Node *links;                        // Game.links (game.h:159)
} Unk800F4410;

typedef struct {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    u8 pad6[0x12];
    u16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    u8 pad1A[0x30 - 0x1A];
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
} Arg;

extern Player D_800EC2A0_player;
extern Unk800F4410 D_800F4410_gameHi;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void RoomObj_LinkTrigger_8008BA60(Arg *, Node *, s32, s16);

s32 RoomObj_RunLinks_8008B8D8(Arg *obj, s16 id) {
    s16 idx;
    s32 dist;
    Node *node;

    idx = obj->link;
    if (idx < 0) {
        return 0;
    }

    {
        dist = Vec_Length_80046638(D_800EC2A0_player.posX - obj->x, D_800EC2A0_player.posY - obj->y, D_800EC2A0_player.posZ - obj->z);
        obj->flags &= ~0x100;
        do {
            node = &D_800F4410_gameHi.links[idx];
            switch (node->type) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
                break;
            case 3:
                RoomObj_LinkTrigger_8008BA60(obj, node, dist, id);
                break;
            case 5:
                if (node->letter == 0x50 && node->unk4 >= 0 && node->unk6 >= 0) {
                    if ((D_800F4410_gameHi.roomObjs[node->unk4].flags & 0xF) == 1) {
                        D_800F4410_gameHi.pathNodes[node->unk6].next = node->unk8;
                    } else {
                        D_800F4410_gameHi.pathNodes[node->unk6].next = node->unkA;
                    }
                }
                break;
            }

            idx = node->next;
        } while (idx >= 0);
    }

    return 0;
}
