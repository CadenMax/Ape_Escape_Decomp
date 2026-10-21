#include "ctx.h"
#include "sound.h"

extern SndBank D_8016ED00_sndBanks[];
extern SndVoice D_8016E370_sndVoices[];

s32 Snd_CloseBank_801278DC(s16 bank) {
    s16 i;

    if (((bank & 0xFF80) == 0) && (D_8016ED00_sndBanks[bank].used == 1)) {
        for (i = 0; i < 0x18; i++) {
            if ((D_8016E370_sndVoices[i].active == 1) && (D_8016E370_sndVoices[i].bank == bank)) {
                return -1;
            }
        }

        D_8016ED00_sndBanks[bank].used = 0;
        D_8016ED00_sndBanks[bank].hdr = 0;
        D_8016ED00_sndBanks[bank].spuAddr = 0;
        return 0;
    }

    return -1;
}
