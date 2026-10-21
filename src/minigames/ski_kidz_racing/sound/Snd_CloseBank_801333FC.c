#include "ctx.h"
#include "sound.h"

extern SndBank D_8017E4C0_sndBanks[];
extern SndVoice D_8017DB30_sndVoices[];

s32 Snd_CloseBank_801333FC(s16 bank) {
    SndVoice *q;
    s16 i;

    if ((bank & 0xFF80) == 0) {
        if (D_8017E4C0_sndBanks[bank].used == 1) {
            for (i = 0; i < 0x18; i++) {
                q = &D_8017DB30_sndVoices[i];
                if (q->active == 1 && q->bank == bank) {
                    return -1;
                }
            }

            D_8017E4C0_sndBanks[bank].used = 0;
            D_8017E4C0_sndBanks[bank].hdr = 0;
            D_8017E4C0_sndBanks[bank].spuAddr = 0;
            return 0;
        }
    }

    return -1;
}
