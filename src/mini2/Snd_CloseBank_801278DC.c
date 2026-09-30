#include "ctx.h"
#include "sound.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk8016ED00;

extern Unk8016ED00 D_8016ED00_sndBanks[];
extern SndVoice D_8016E370_sndVoices[];

s32 Snd_CloseBank_801278DC(s16 arg0) {
    s16 i;

    if (((arg0 & 0xFF80) == 0) && (D_8016ED00_sndBanks[arg0].unk0 == 1)) {
        for (i = 0; i < 0x18; i++) {
            if ((D_8016E370_sndVoices[i].active == 1) && (D_8016E370_sndVoices[i].bank == arg0)) {
                return -1;
            }
        }
        D_8016ED00_sndBanks[arg0].unk0 = 0;
        D_8016ED00_sndBanks[arg0].unk4 = 0;
        D_8016ED00_sndBanks[arg0].unk8 = 0;
        return 0;
    }
    return -1;
}
