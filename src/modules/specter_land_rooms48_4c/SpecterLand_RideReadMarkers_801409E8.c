#include "ctx.h"

typedef struct Node {
    s16 type;
    s16 letter;                         // link letter ('P', 'S', 'E' markers here)
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;
} Node;

typedef struct Glob {
    u8 pad0[0x220];
    Node *links;                        // Game.links (D_800F4410_gameHi + 0x220 = 0x800EC410 + 0x8220)
} Glob;

typedef struct Arg {
    u8 pad0[0x30];
    s16 link;                           // 0x30 RoomObj.link: first link node, -1 = none
} Arg;

extern Glob D_800F4410_gameHi;

s32 SpecterLand_RideReadMarkers_801409E8(Arg *obj, s32 *out) {
    s16 i;
    Node *n;

    out[0] = -1;
    out[1] = -1;
    out[2] = -1;
    out[3] = -1;
    out[4] = 0xFFFF;
    i = obj->link;
    if (i < 0) {
        return 0;
    }

    do {
        n = &D_800F4410_gameHi.links[i];
        if (n->type == 7) {
            if (n->letter == 'P') {
                out[0] = n->unk6;
                out[1] = n->unk8;
                out[2] = n->unkA;
            } else if (n->letter == 'S') {
                out[3] = n->unk4;
            } else if (n->letter == 'E') {
                out[4] = n->unk4;
            }
        }

        i = n->next;
    } while (i >= 0);

    return 0;
}
