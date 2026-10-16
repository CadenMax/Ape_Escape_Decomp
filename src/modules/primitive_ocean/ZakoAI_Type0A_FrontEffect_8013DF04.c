#include "ctx.h"
#include "zako.h"

// memory order is x, y, z: the field named z is the y slot and the one named y the z slot
typedef struct Pos3 {
    s16 x;
    s16 z;
    s16 y;
} Pos3;

extern void Effect_Spawn_80069918(int, Pos3 *);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type0A_FrontEffect_8013DF04(Zako *z) {
    Pos3 pos;

    pos.x = z->posX + ((s32) (z->dir.vx * 0x19) >> 9);
    pos.z = -0x8E4;
    pos.y = z->posZ + ((s32) (z->dir.vz * 0x19) >> 9);
    Effect_Spawn_80069918(0x100, &pos);
    Obj_PlaySE_80055424(z, 0xA3);
}
