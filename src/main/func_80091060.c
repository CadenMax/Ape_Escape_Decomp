#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s8 pad0[4];
    s16 unk4;
} StructArg80091060;

extern Player D_800EC2A0_player;
extern Game D_800EC410;
extern void func_8009B490(s32);

s32 func_80091060(StructArg80091060 *arg0) {
    RoomObj *e;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;

    e = &D_800EC410.roomObjs[arg0->unk4];
    if (e->flags & 0x8000) {
        return 0;
    }
    dx = e->x - D_800EC2A0_player.posX;
    dz = e->z - D_800EC2A0_player.posZ;
    r = e->sizeX;
    if (((dx * dx) + (dz * dz)) >= (r * r)) {
        return 0;
    }
    y = e->y;
    if (D_800EC2A0_player.posY < (y - e->sizeY)) {
        return 0;
    }
    if (y < D_800EC2A0_player.posY) {
        return 0;
    }
    func_8009B490(0);
    return 0;
}
