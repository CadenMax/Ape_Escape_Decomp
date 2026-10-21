#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // link node type: 3 = trigger letter (RoomObj_LinkTrigger), 5 = path switch
    s16 letter;                         // letter code: RoomObj_LinkTrigger_8008BA60 switches on 'A' (no-op), 'M', 'T', 'C', 'S', 'Z'; type 5 tests 'P' (0x50)
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;                           // index of the next link node, < 0 = end of chain
} Node;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void RoomObj_ResetToBase_8008BE94(RoomObj *);

s32 RoomObj_LinkTrigger_8008BA60(RoomObj *a, Node *n, s32 dist, s16 id) {
    s16 type;
    s16 kind;
    s32 lo;
    u16 st;
    RoomObj *t;
    s16 c;
    s16 m;
    s32 h;
    s16 v;

    type = a->kind & 0xFF;
    kind = a->kind & 0xF00;

    switch (n->letter) {
    case 'A':
        break;
    case 'M':
        if (D_800EC2A0_player.floorObj == id) {
            u16 st = a->flags;
            if ((st & 0xF) == 1 && (D_800EC2A0_player.stateFlags & 0xF0) != 0x60) {
                a->flags = (st & 0x8000) | 2;

                if (type == 0) {
                    a->unk1C = 0x20;
                    a->unk32 = n->unk4;
                    a->unk34 = st & 0xF;
                }
                break;
            }
            else if ((a->flags & 0xF) == 2 && a->unk34 == 0 && type == 0) {
                a->flags = (a->flags & 0x8000) | 1;
                a->unk1C = 0;
                a->unk34 = 0;
            }
            break;
        }

        lo = a->flags & 0xF;
        if (lo == 2 && (type == 2 || type == 8 || type == 0xC) && a->unk32 == 0) {
            a->flags = (a->flags & 0x8000) | 1;
        }
        break;
    case 'T':
        if (n->unk4 >= 0) {
            dist = Vec_Length_80046638(D_800EC410_game.roomObjs[n->unk4].x - a->x, D_800EC410_game.roomObjs[n->unk4].y - a->y, D_800EC410_game.roomObjs[n->unk4].z - a->z);
        }

        if (dist < n->unk6) {
            u16 st = a->flags;
            lo = st & 0xF;
            if (lo != 1) {
                break;
            }

            a->flags = (st & 0x8000) | 2;

            if (type == 0) {
                a->unk1C = 0x20;
                a->unk32 = 0;
                a->unk34 = lo;
            }

            a->flags |= 0x100;
            break;
        }

        lo = a->flags & 0x10F;
        if (lo == 2 && (type == 2 || type == 8 || type == 0xC) && a->unk32 == 0) {
            a->flags = (a->flags & 0x8000) | 1;
        }
        break;
    case 'C':
        if (n->unk4 < dist) {
            RoomObj_ResetToBase_8008BE94(a);
        }
        break;
    case 'S':
        st = a->flags;
        if ((st & 0xF) != 1) {
            break;
        }

        if ((D_800EC410_game.roomObjs[n->unk4].flags & 0xF) != 2) {
            break;
        }

        a->flags = (st & 0x8000) | 2;

        if (type != 0) {
            break;
        }

        a->unk1C = 0x20;
        a->unk32 = n->unk6;
        a->unk34 = st & 0xF;
        break;
    case 'Z':
        if ((a->flags & 0xF) != 2) {
            break;
        }

        if (n->unk6 == 0 || (a->kind & 0xF00) == 0x600) {
            a->unk1C = n->unk4;
            break;
        }

        c = ++a->unk32;
        if (a->unk34 == 0) {
            if (c > n->unkA) {
                a->unk32 = 0;
                a->unk34 = 1;
            }

        zero:
            a->unk1C = 0;
            break;
        } else {
            if (c > (m = n->unk8)) {
                a->unk32 = 0;
                a->unk34 = 0;
                // shares the unk1C = 0 tail above; written out here it lands in this branch instead; needed for the byte match
                goto zero;
            } else {
                if (kind == 0x300) {
                    h = m / 2;
                    if (c < h) {
                        a->unk1C = n->unk4 * c / h;
                        break;
                    }

                    v = n->unk4 - n->unk4 * (c - h) / h;
                } else {
                    v = n->unk4;
                }

                a->unk1C = v;
                break;
            }
        }
        break;
    }

    return 0;
}
