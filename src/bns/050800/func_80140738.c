#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

typedef struct Box {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
} Box;

extern Game D_800EC410;

void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
void func_80091E04(s32, Box *, s32);

s32 func_80140738(Arg *arg0) {
    Box sp10;
    RoomObj *ent;
    s16 temp_v1;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    ent->flags |= 0x8000;
    if (ent->unk22 == 0x64) {
        Sound_PlaySEAt_80087AF8(0xB7, ent);
    }
    temp_v1 = arg0->unk8;
    if (temp_v1 >= 0) {
        if (temp_v1 < 2) {
            if (ent->sizeX < 0x40) {
                return 0;
            }
        } else if (temp_v1 < 4) {
            if (ent->sizeZ < 0x40) {
                return 0;
            }
        }
    }
    sp10.x0 = ent->x;
    sp10.y0 = ent->y + 0x20;
    sp10.z0 = ent->z;
    sp10.x1 = ent->sizeX + 0x60;
    sp10.y1 = ent->sizeY + 0x40;
    sp10.z1 = ent->sizeZ + 0x60;
    func_80091E04(arg0->unk8, &sp10, 0x80);
    return 0;
}
