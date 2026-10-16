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
extern u8 D_800B1E04_waterRing[];

extern void Effect_SpawnWaterGlow_8006EF68(Vec3h *arg0);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Boat splashes (the three BoatRidden callbacks): every other frame a water glow (Effect_SpawnWaterGlow) behind the ridden object D_800B4E84_stageObj, plus a water ring D_800B1E04_waterRing at it every 8th frame (every 16th while a stick is pushed); and splash 0x10F + water ring at an offset to either side (perpendicular to the player's dir) for each of unk8D/unk8C with bit 0x10 set.
void Boat_UpdateSplashes_8006C018(void) {
    Vec3h pos;
    StageObj *boat;
    s32 mask;

    boat = D_800B4E84_stageObj;
    pos.y = boat->posY + 0x20;
    if (!(D_800EC410_game.frame & 1)) {
        mask = ((D_800E53E0_pad.leftMag | D_800E53E0_pad.rightMag) != 0) * 8;
        pos.x = boat->posX - (D_800EC2A0_player.dir.vx / 64);
        pos.z = boat->posZ - (D_800EC2A0_player.dir.vz / 64);
        Effect_SpawnWaterGlow_8006EF68(&pos);
        if (!(D_800EC410_game.frame & (mask + 7))) {
            pos.x = boat->posX;
            pos.z = boat->posZ;
            Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        }
    }
    pos.y = boat->posY;
    if (D_800B4E84_stageObj->unk8D & 0x10) {
        pos.x = boat->posX - (D_800EC2A0_player.dir.vz / 20);
        pos.z = boat->posZ + (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &pos);
    }
    if (D_800B4E84_stageObj->unk8C & 0x10) {
        pos.x = boat->posX + (D_800EC2A0_player.dir.vz / 20);
        pos.z = boat->posZ - (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &pos);
    }
}
