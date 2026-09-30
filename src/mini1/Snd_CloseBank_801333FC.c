#include "ctx.h"
#include "sound.h"

typedef struct Struct8017E4C0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct8017E4C0;

extern Struct8017E4C0 D_8017E4C0_sndBanks[];
extern SndVoice D_8017DB30_sndVoices[];

s32 Snd_CloseBank_801333FC(s16 arg0) {
    SndVoice *q;
    s16 i;

    if ((arg0 & 0xFF80) == 0) {
        if (D_8017E4C0_sndBanks[arg0].unk0 == 1) {
            for (i = 0; i < 0x18; i++) {
                q = &D_8017DB30_sndVoices[i];
                if (q->active == 1 && q->bank == arg0) {
                    return -1;
                }
            }
            D_8017E4C0_sndBanks[arg0].unk0 = 0;
            D_8017E4C0_sndBanks[arg0].unk4 = 0;
            D_8017E4C0_sndBanks[arg0].unk8 = 0;
            return 0;
        }
    }
    return -1;
}
