#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[];
extern SndBank D_800E1240_sndBanks[];

s32 Snd_CloseBank_800A1DAC(s16 bank) {
    s16 i;

    if ((bank & 0xFF80) == 0) {
        if (D_800E1240_sndBanks[bank].used == 1) {
            for (i = 0; i < 0x18; i++) {
                if (D_800E08B0_sndVoices[i].active == 1 && D_800E08B0_sndVoices[i].bank == bank) {
                    return -1;
                }
            }

            D_800E1240_sndBanks[bank].used = 0;
            D_800E1240_sndBanks[bank].hdr = 0;
            D_800E1240_sndBanks[bank].spuAddr = 0;
            return 0;
        }
    }

    return -1;
}
