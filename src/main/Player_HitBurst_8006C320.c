#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern u8 D_800B4E48_playerBodyPoint[];

// // Effect 0x10C at Spike's body point D_800B4E48_playerBodyPoint (posY - 0x80). Player_HandleContact on a damaging hit whose sub-kind is not 0x100.
void Player_HitBurst_8006C320(void) {
    Effect_Spawn_80069918(0x10C, D_800B4E48_playerBodyPoint);
}
