#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Vec3s80091140 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s80091140;

extern Game D_800EC410_game;
extern s32 Stage_IsTimed_80097758(void);
extern s16 MessageObj_Add_8007174C(s16, Vec3s80091140 *, s16);

s32 MessageObj_Init_80091140(Mechanism *e) {
    Vec3s80091140 pos;
    RoomObj *ent;

    ent = &D_800EC410_game.roomObjs[e->roomObj];
    ent->flags = (ent->flags & 0xFFF0) | 1;

    if (Stage_IsTimed_80097758() != 0) {
        e->state = 2;
        ent->flags |= 0x8000;
    } else {
        ent->sizeZ = 0x50;
        ent->sizeX = 0x50;
        ent->sizeY = 0x100;
        pos.x = ent->x;
        pos.y = ent->y;
        pos.z = ent->z;
        // unkA is the message object's type (MessageObj_DrawAll: 0/1 use messageModel, others messageModel2) and unkC its angle; unk14 keeps the index MessageObj_Add returns
        e->unk14 = MessageObj_Add_8007174C(e->unkA, &pos, e->unkC);
        e->unk6 = 0;

        if (((u32) (D_800EC410_game.room - 0x5C) < 7U) || (e->unk8 == 0)) {
            e->state = 0;
        } else {
            e->state = 1;
        }

        e->unk10 = 0;
    }

    return 0;
}
