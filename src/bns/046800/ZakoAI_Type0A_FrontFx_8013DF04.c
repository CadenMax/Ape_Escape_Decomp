#include "ctx.h"
#include "zako.h"

typedef struct Pos3 {
    s16 x;
    s16 z;
    s16 y;
} Pos3;

extern void Effect_Spawn_80069918(int, Pos3 *);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type0A_FrontFx_8013DF04(Zako *arg0) {
    Pos3 sp10;

    sp10.x = arg0->posX + ((s32) (arg0->dir.vx * 0x19) >> 9);
    sp10.z = -0x8E4;
    sp10.y = arg0->posZ + ((s32) (arg0->dir.vz * 0x19) >> 9);
    Effect_Spawn_80069918(0x100, &sp10);
    Obj_PlaySE_80055424(arg0, 0xA3);
}
