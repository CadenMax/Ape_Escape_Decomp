#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad00[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x54];
    u8 unk84;
    u8 pad85[3];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[2];
} Spark;

extern Spark D_801418A0_bombs[8];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1[];
extern u8 D_80141640_fxScripts[];
extern void Effect_SpawnFrom_8006974C(s32, s16 *, void *, s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_BossBombFire_8013F5A8(s16 *pos) {
    s32 i;
    s32 n;
    u16 r;
    u32 nv;
    u32 r2;
    s16 d;

    Player *cam;
    Spark *p = D_801418A0_bombs;
    for (i = 0; i < 8; i++, p++) {
        if (p->unk84 == 0) {
            cam = &D_800EC2A0_player;
            p->unk84 = 1;
            p->x = pos[0];
            p->y = pos[1];
            r = D_800AE9D0_rand1[0];
            { s32 z = pos[2]; r = r * 5 + 1; p->z = z; }
            D_800AE9D0_rand1[0] = r;
            r = (r >> 8) & 0x1F;
            d = (cam->posX - pos[0]) / 24;
            r2 = D_800AE9D0_rand1[0] * 5 + 1; D_800AE9D0_rand1[0] = r2;
            nv = r;
            p->unk88 = d + nv - 15;
            p->unk8A = -16;
            p->unk8C = ((r2 >> 8) & 0xF) + 30;
            Effect_SpawnFrom_8006974C(0xCA, pos, D_80141640_fxScripts, 0);
            for (n = 8; n > 0; n--) {
                Effect_SpawnFrom_8006974C(0xCB, pos, D_80141640_fxScripts, 0);
            }
            Sound_PlaySE_800878D0(0x4B);
            return;
        }
    }
}
