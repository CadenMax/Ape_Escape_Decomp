#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Node {
/* 0x00 */ s16 unk0;
/* 0x02 */ s16 unk2;
/* 0x04 */ s16 unk4;
/* 0x06 */ s16 unk6;
/* 0x08 */ s16 unk8;
/* 0x0A */ s16 unkA;
/* 0x0C */ s16 unkC;
/* 0x0E */ s16 unkE;
/* 0x10 */ s16 unk10;
/* 0x12 */ s16 unk12;
/* 0x14 */ s16 unk14;
/* 0x16 */ s16 unk16;
} Node;

typedef struct Glob {
/* 0x000 */ u8 pad0[0x214];
/* 0x214 */ RoomObj *unk214;
/* 0x218 */ u8 pad218[0x228 - 0x218];
/* 0x228 */ Node *unk228;
} Glob;

extern Game D_800EC410;
extern Glob D_800F4410;
extern RoomModel *D_800B4E24;

s32 func_8014134C(Node *arg0) {
    RoomObj *obj;
    Node *n;
    s32 idx;
    s16 e;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        e = obj->model;
        if (e >= 0) {
            D_800B4E24[e].areaMask = 0;
        }
    }
    if (arg0->unk14 == 1) {
        e = obj->model;
        if (e >= 0) {
            D_800B4E24[e].areaMask = 0xFFFF;
        }
        obj->flags = (obj->flags & 0xFFF0) | 2;
        idx = arg0->unkA;
        arg0->unkE = obj->x;
        arg0->unk10 = obj->y;
        arg0->unk12 = obj->z;
        while (idx >= 0) {
            n = &D_800F4410.unk228[idx];
            obj = &D_800F4410.unk214[n->unk4];
            e = obj->model;
            if (e >= 0) {
                D_800B4E24[e].areaMask = 0xFFFF;
            }
            idx = n->unkA;
        }
    }
    return 0;
}
