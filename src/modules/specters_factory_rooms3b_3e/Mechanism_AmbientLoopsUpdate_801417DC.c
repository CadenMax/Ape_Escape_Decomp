#include "ctx.h"
#include "player.h"

typedef struct Actor801417DC {
    u8 pad0[0xA];
    s16 limitY;                         // y limit for the SE 0xB0 loop: it starts while the player's posY < limitY (above it, y grows down) and posZ < 0xE00; stops when posY > limitY or posZ > 0xE00
    u8 padC[0x8];
    s16 loopSE7C;                       // Sound_PlayLooped handle of the SE 0x7C loop, -1 = none
    s16 loopSEB0;                       // Sound_PlayLooped handle of the SE 0xB0 loop, -1 = none
} Actor801417DC;

extern Player D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);

s32 Mechanism_AmbientLoopsUpdate_801417DC(Actor801417DC *e) {
    s32 slot;
    s32 slot2;

    slot = e->loopSEB0;
    if (slot >= 0) {
        if ((e->limitY < D_800EC2A0_player.posY) || (D_800EC2A0_player.posZ >= 0xE01)) {
            Sound_StopSE_80088144(0xB0, slot);
            e->loopSEB0 = -1;
        } else if (D_800EC2A0_player.posZ < 0x600) {
            Sound_ScaleSEVolume_80087C7C(0xB0, slot, 0x800, 0x800);
        } else {
            Sound_ScaleSEVolume_80087C7C(0xB0, slot, 0xE00 - D_800EC2A0_player.posZ, 0x800);
        }
    } else if ((D_800EC2A0_player.posY < e->limitY) && (D_800EC2A0_player.posZ < 0xE00)) {
        e->loopSEB0 = Sound_PlayLooped_800879B8(1, 0xB0);
    }

    slot2 = e->loopSE7C;
    if (slot2 >= 0) {
        if ((D_800EC2A0_player.posZ >= 0xE00) || (D_800EC2A0_player.posY < -0xB00)) {
            Sound_StopSE_80088144(0x7C, slot2);
            e->loopSE7C = -1;
        } else if (D_800EC2A0_player.posZ < 0x600) {
            Sound_ScaleSEVolume_80087C7C(0x7C, slot2, 0x800, 0x800);
        } else {
            Sound_ScaleSEVolume_80087C7C(0x7C, slot2, 0xE00 - D_800EC2A0_player.posZ, 0x800);
        }
    } else if ((D_800EC2A0_player.posY >= -0xAFF) || (D_800EC2A0_player.posZ < 0xE00)) {
        e->loopSE7C = Sound_PlayLooped_800879B8(1, 0x7C);
    }

    return 0;
}
