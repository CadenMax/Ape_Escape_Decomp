#include "ctx.h"
#include "pad.h"
#include "player.h"
#include "game.h"
#include "stageobj.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3h;

extern StageObj *D_800B4E84_stageObj;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern u8 D_800B1E04[];

extern void Effect_SpawnRipple_8006EF68(Vec3h *arg0);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// // Boat splashes (the three BoatRidden callbacks): ripples behind the ridden object D_800B4E84_stageObj every other frame, and splash 0x10F + water ring D_800B1E04 for each oar whose unk8C/unk8D bit 0x10 is set.
void Boat_UpdateSplashes_8006C018(void) {
    Vec3h sp18;
    StageObj *p;
    s32 mask;

    p = D_800B4E84_stageObj;
    sp18.y = p->posY + 0x20;
    if (!(D_800EC410_game.frame & 1)) {
        mask = ((D_800E53E0_pad.leftMag | D_800E53E0_pad.rightMag) != 0) * 8;
        sp18.x = p->posX - (D_800EC2A0_player.dir.vx / 64);
        sp18.z = p->posZ - (D_800EC2A0_player.dir.vz / 64);
        Effect_SpawnRipple_8006EF68(&sp18);
        if (!(D_800EC410_game.frame & (mask + 7))) {
            sp18.x = p->posX;
            sp18.z = p->posZ;
            Effect_SpawnRings_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        }
    }
    sp18.y = p->posY;
    if (D_800B4E84_stageObj->unk8D & 0x10) {
        sp18.x = p->posX - (D_800EC2A0_player.dir.vz / 20);
        sp18.z = p->posZ + (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &sp18);
    }
    if (D_800B4E84_stageObj->unk8C & 0x10) {
        sp18.x = p->posX + (D_800EC2A0_player.dir.vz / 20);
        sp18.z = p->posZ - (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &sp18);
    }
}
