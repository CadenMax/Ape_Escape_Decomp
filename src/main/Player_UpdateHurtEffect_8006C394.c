#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
} Struct800BAE38;

extern Struct800BAE38 D_800BAE38_waterFx;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u32 D_800EC398_playerColourTarget;
extern u16 D_800BAE3E;
extern u8 D_800B4E40_playerFootPoint[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnSmokeSmall_8006D5E8(void *arg0);
extern void Effect_SpawnZigzag_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// // Runs the hurt effect started by func_8006C348 while unk6 counts down (kind 1 particles 0x24/3, kind 2 sparks + small smoke, kind 3 zigzags), then restores colourTarget to 0xFFFFFF.
void Player_UpdateHurtEffect_8006C394(void) {
    Vec3s16 sp10;
    Player *p;
    s32 i;
    s32 id;

    if (D_800BAE38_waterFx.unk6 == 0) {
        D_800EC398_playerColourTarget = 0xFFFFFF;
        return;
    }
    D_800BAE38_waterFx.unk6--;
    switch (D_800BAE38_waterFx.unk2) {
    case 1:
        i = 0;
        p = &D_800EC2A0_player;
        for (; i < 2; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.x = (p->posX + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.y = p->posY - ((D_800AE9D0_rand1 >> 10) + 0x40);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.z = (p->posZ + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            Effect_Spawn_80069918(0x24, &sp10);
            Effect_Spawn_80069918(3, &sp10);
        }
        break;
    case 2:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.x = (D_800EC2A0_player.posX + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.y = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 >> 8) & 0x3F) + 0x20);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.z = (D_800EC2A0_player.posZ + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        Effect_Spawn_80069918(2, &sp10);
        id = 0x1C;
        if (D_800BAE38_waterFx.unk6 & 1) {
            id = 7;
        }
        Effect_Spawn_80069918(id, &sp10);
        if ((D_800BAE3E & 3) == 0) {
            Effect_SpawnSmokeSmall_8006D5E8(&sp10);
        }
        break;
    case 3:
        if ((D_800BAE38_waterFx.unk6 & 3) == 0) {
            Effect_SpawnZigzag_80070BD0(D_800B4E40_playerFootPoint, 0, 0, 0x40);
        }
        break;
    }
}
