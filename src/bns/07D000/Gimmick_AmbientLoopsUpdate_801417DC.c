#include "ctx.h"
#include "player.h"

typedef struct Actor801417DC {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x8];
    s16 unk14;
    s16 unk16;
} Actor801417DC;

extern Player D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_AmbientLoopsUpdate_801417DC(Actor801417DC *arg0) {
    s32 temp_a1;
    s32 temp_a1_2;

    temp_a1 = arg0->unk16;
    if (temp_a1 >= 0) {
        if ((arg0->unkA < D_800EC2A0_player.posY) || (D_800EC2A0_player.posZ >= 0xE01)) {
            Sound_StopSE_80088144(0xB0, temp_a1);
            arg0->unk16 = -1;
        } else if (D_800EC2A0_player.posZ < 0x600) {
            Sound_ScaleSEVolume_80087C7C(0xB0, temp_a1, 0x800, 0x800);
        } else {
            Sound_ScaleSEVolume_80087C7C(0xB0, temp_a1, 0xE00 - D_800EC2A0_player.posZ, 0x800);
        }
    } else if ((D_800EC2A0_player.posY < arg0->unkA) && (D_800EC2A0_player.posZ < 0xE00)) {
        arg0->unk16 = Sound_PlayLooped_800879B8(1, 0xB0);
    }
    temp_a1_2 = arg0->unk14;
    if (temp_a1_2 >= 0) {
        if ((D_800EC2A0_player.posZ >= 0xE00) || (D_800EC2A0_player.posY < -0xB00)) {
            Sound_StopSE_80088144(0x7C, temp_a1_2);
            arg0->unk14 = -1;
        } else if (D_800EC2A0_player.posZ < 0x600) {
            Sound_ScaleSEVolume_80087C7C(0x7C, temp_a1_2, 0x800, 0x800);
        } else {
            Sound_ScaleSEVolume_80087C7C(0x7C, temp_a1_2, 0xE00 - D_800EC2A0_player.posZ, 0x800);
        }
    } else if ((D_800EC2A0_player.posY >= -0xAFF) || (D_800EC2A0_player.posZ < 0xE00)) {
        arg0->unk14 = Sound_PlayLooped_800879B8(1, 0x7C);
    }
    return 0;
}
