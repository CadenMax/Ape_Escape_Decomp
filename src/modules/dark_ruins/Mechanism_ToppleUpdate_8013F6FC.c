#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

// Tips its room object over by 90 degrees (unk6 += 0x80 per frame to 0x400) once unk34 / unk36 (a kind-1 box's
// last x / z move) become non-zero, and re-lays the collision box on its side. It always tips in direction 7 (it sets
// unk8 = 7 when it starts; cases 2, 3 and 6 are reached only if something else writes unk8). It is the pushable
// block of room 0x0B's letter (message 79, PAL .bin 0x2C3735 / 0x2C3777, "Try pushing a block that looks out of
// place"): Spike pushing the green hand-print block starts it and it tips the block over (seen in PCSX-Redux, in-game tests round 14). In room 0x0B its box (object 0x50) is kind 1, 0x100 x 0x200 x 0x100, and the BreakOnContact
// entry (box 0x3C, unkA = 0x50) breaks when that object enters its box.
s32 Mechanism_ToppleUpdate_8013F6FC(Mechanism *g) {
    RoomObj *e;
    u16 oldSize;

    e = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            g->state = 1;
            g->unk6 = 0;
            e->flags |= 0x8000;
            e->z -= (s16)e->sizeZ / 2;
            g->unk8 = 7;
        }
        break;
    case 1:
        g->unk6 += 0x80;
        if ((s16)g->unk6 >= 0x400) {
            g->unk6 = 0x400;
            g->state = 2;

            switch (g->unk8) {
            case 6:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 2:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 7:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 3:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            }

            e->unk1C = 0x20;
        }
    case 2:
        RoomModel_RotateByDir_80091CE4(g->unk8, e->model, (s16)g->unk6);
        break;
    }

    return 0;
}
