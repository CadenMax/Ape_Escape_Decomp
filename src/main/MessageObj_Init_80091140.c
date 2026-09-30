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

s32 MessageObj_Init_80091140(SpawnEntry *arg0) {
    Vec3s80091140 sp10;
    RoomObj *ent;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    ent->flags = (ent->flags & 0xFFF0) | 1;
    if (Stage_IsTimed_80097758() != 0) {
        arg0->state = 2;
        ent->flags |= 0x8000;
    } else {
        ent->sizeZ = 0x50;
        ent->sizeX = 0x50;
        ent->sizeY = 0x100;
        sp10.x = ent->x;
        sp10.y = ent->y;
        sp10.z = ent->z;
        arg0->unk14 = MessageObj_Add_8007174C(arg0->unkA, &sp10, arg0->unkC);
        arg0->unk6 = 0;
        if (((u32) (D_800EC410_game.room - 0x5C) < 7U) || (arg0->unk8 == 0)) {
            arg0->state = 0;
        } else {
            arg0->state = 1;
        }
        arg0->unk10 = 0;
    }
    return 0;
}
