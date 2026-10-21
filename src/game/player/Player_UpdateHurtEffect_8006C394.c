#include "ctx.h"
#include "effect.h"
#include "player.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern WaterEffect D_800BAE38_playerEffect;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u32 D_800EC398_playerColourTarget;
extern u16 D_800BAE3E_hurtEffectTimer;
extern u8 D_800B4E40_playerFootPoint[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnPuffSmall_8006D5E8(void *arg0);
extern void Effect_SpawnZigzag_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// Runs the hurt effect started by Player_StartHurtEffect_8006C348 while hurtTimer counts down (kind 1: two each of effects 0x24 and 3 around the body; kind 2: effects 2 and 0x1C / 7 plus Effect_SpawnPuffSmall every 4th frame; kind 3: a zigzag at the foot point every 4th frame), then restores colourTarget to 0xFFFFFF.
void Player_UpdateHurtEffect_8006C394(void) {
    Vec3s16 pos;
    Player *p;
    s32 i;
    s32 id;

    if (D_800BAE38_playerEffect.hurtTimer == 0) {
        D_800EC398_playerColourTarget = 0xFFFFFF;
        return;
    }

    D_800BAE38_playerEffect.hurtTimer--;

    switch (D_800BAE38_playerEffect.hurtKind) {
    case 1:
        i = 0;
        p = &D_800EC2A0_player;

        for (; i < 2; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.x = (p->posX + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.y = p->posY - ((D_800AE9D0_rand1 >> 10) + 0x40);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.z = (p->posZ + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            Effect_Spawn_80069918(0x24, &pos);
            Effect_Spawn_80069918(3, &pos);
        }
        break;
    case 2:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.x = (D_800EC2A0_player.posX + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.y = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 >> 8) & 0x3F) + 0x20);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.z = (D_800EC2A0_player.posZ + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        Effect_Spawn_80069918(2, &pos);
        id = 0x1C;

        if (D_800BAE38_playerEffect.hurtTimer & 1) {
            id = 7;
        }

        Effect_Spawn_80069918(id, &pos);

        if ((D_800BAE3E_hurtEffectTimer & 3) == 0) {
            Effect_SpawnPuffSmall_8006D5E8(&pos);
        }
        break;
    case 3:
        if ((D_800BAE38_playerEffect.hurtTimer & 3) == 0) {
            Effect_SpawnZigzag_80070BD0(D_800B4E40_playerFootPoint, 0, 0, 0x40);
        }
        break;
    }
}
