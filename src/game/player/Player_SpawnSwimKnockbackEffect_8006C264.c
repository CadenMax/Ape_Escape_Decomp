#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Ten effect 0x12 (the water effect of Player_UpdateWaterEffects and WaterNet_ShotUpdate_8007C72C) around Spike's body (random x/z within +-0x40, y - 0x80); in game a large pale white-blue cloud round Spike, not discrete bubbles (2026-10-09-ingame-tests-round3/R1-verdicts.tsv). Player_HandleContact, for the knockback in stateFlags class 0xC0 (state 0x4C; the ledger's swimhit run hit Spike while swimming, state 0x46 -> 0x4C).
void Player_SpawnSwimKnockbackEffect_8006C264(void) {
    s32 i;
    Player *p;
    s16 pos[3];

    i = 0;
    p = &D_800EC2A0_player;
    do {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos[0] = (p->posX + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
        pos[1] = p->posY - 0x80;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos[2] = (p->posZ + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
        Effect_Spawn_80069918(0x12, pos);
        i++;
    } while (i < 10);
}
