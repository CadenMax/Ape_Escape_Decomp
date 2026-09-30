#include "ctx.h"
#include "sound.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct800E1240;

extern SndVoice D_800E08B0_sndVoices[];
extern Struct800E1240 D_800E1240_sndBanks[];

s32 Snd_CloseBank_800A1DAC(s16 arg0) {
    s16 i;

    if ((arg0 & 0xFF80) == 0) {
        if (D_800E1240_sndBanks[arg0].unk0 == 1) {
            for (i = 0; i < 0x18; i++) {
                if (D_800E08B0_sndVoices[i].active == 1 && D_800E08B0_sndVoices[i].bank == arg0) {
                    return -1;
                }
            }
            D_800E1240_sndBanks[arg0].unk0 = 0;
            D_800E1240_sndBanks[arg0].unk4 = 0;
            D_800E1240_sndBanks[arg0].unk8 = 0;
            return 0;
        }
    }
    return -1;
}
