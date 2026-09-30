#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030200(s16 *, s16 *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Weapon_Spawn_80059324(s16 *, Zako *, s32, s16 *);

void ZakoAI_Type1B_Shoot_8013DF80(Zako *z) {
    s16 pos[3];
    s16 vel[3];
    s32 dz;
    u8 phase;

    phase = z->countdown % 5;
    if (phase == 0) {
        vel[0] = (D_800EC2A0_player.posX + ((func_8002FC40((D_800EC410_game.frame << 12) / 100) * 400) / 4096)) - z->posX;
        dz = (func_8002FB70((D_800EC410_game.frame << 12) / 100) * 400) / 4096;
        vel[2] = (D_800EC2A0_player.posZ + dz) - z->posZ;
        vel[1] = D_800EC2A0_player.posY - ((u16)z->posY + 0x7D);
        func_80030200(vel, vel, dz);
        vel[0] = vel[0] / 32;
        vel[1] = vel[1] / 32;
        vel[2] = vel[2] / 32;
        pos[0] = z->posX + (vel[0] * 3);
        pos[1] = (z->posY + (vel[1] * 2)) - 100;
        pos[2] = z->posZ + (vel[2] * 3);
        Obj_PlaySE_80055424(z, 0x58);
        Weapon_Spawn_80059324(pos, z, 1, vel);
    } else if (phase == 2) {
        Obj_PlaySE_80055424(z, 0x58);
    }
}
