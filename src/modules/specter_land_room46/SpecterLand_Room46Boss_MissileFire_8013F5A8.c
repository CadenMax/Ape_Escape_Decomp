#include "ctx.h"
#include "player.h"
#include "room46boss.h"

extern Room46BossMissile D_801418A0_missiles[8];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1[];
extern u8 D_80141640_effectScripts[];
extern void Effect_SpawnFrom_8006974C(s32, s16 *, void *, s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Room46Boss_MissileFire_8013F5A8(s16 *pos) {
    s32 i;
    s32 n;
    u16 r;
    u32 nv;
    u32 r2;
    s16 d;

    Player *cam;
    Room46BossMissile *p = D_801418A0_missiles;
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            cam = &D_800EC2A0_player;
            p->active = 1;
            p->posX = pos[0];
            p->posY = pos[1];
            r = D_800AE9D0_rand1[0];
            { s32 z = pos[2]; r = r * 5 + 1; p->posZ = z; }
            D_800AE9D0_rand1[0] = r;
            r = (r >> 8) & 0x1F;
            d = (cam->posX - pos[0]) / 24;
            r2 = D_800AE9D0_rand1[0] * 5 + 1; D_800AE9D0_rand1[0] = r2;
            nv = r;
            p->velX = d + nv - 15;
            p->velY = -16;
            p->velZ = ((r2 >> 8) & 0xF) + 30;
            Effect_SpawnFrom_8006974C(0xCA, pos, D_80141640_effectScripts, 0);

            for (n = 8; n > 0; n--) {
                Effect_SpawnFrom_8006974C(0xCB, pos, D_80141640_effectScripts, 0);
            }

            Sound_PlaySE_800878D0(0x4B);
            return;
        }
    }
}
