#include "ctx.h"
#include "sound.h"

typedef struct E1240 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E1240;

extern SndSeq D_800F5B80_sndSeqs[];
extern E1240 D_800E1240_sndBanks[];
extern u8 *D_800E1914_sndSeqData;

s16 Snd_OpenSeq_800A1E90(s16 id, u8 *data) {
    SndSeq *p = D_800F5B80_sndSeqs;
    u16 i;
    u16 j;
    u16 *h;

    if (((s32)data & 3) == 0) {
        if (!(id & 0xFF80) && *(s32 *)(data + 0xC) == 0x71735353) {
            i = 0;
            for (; i < 0x18; i++, p++) {
                if ((*(s32 *)&p->loaded & 0xFF00FF) == 0) {
                    if (D_800E1240_sndBanks[id].unk0 == 0) {
                        break;
                    }
                    p->seActive = 0;
                    p->sePlaying = 0;
                    D_800E1914_sndSeqData = data;
                    p->loaded = 1;
                    p->wait = 0;
                    p->data = data;
                    p->pos = 0x110;
                    p->status = D_800E1914_sndSeqData[0x110];
                    p->data1 = D_800E1914_sndSeqData[p->pos + 1];
                    p->data2 = D_800E1914_sndSeqData[p->pos + 2];
                    p->runStatus = p->status;
                    p->bank = id;
                    for (j = 0; j < 0x10; j++) {
                        D_800E1914_sndSeqData[j * 16 + 0x1E] = (D_800E1914_sndSeqData[0] * D_800E1914_sndSeqData[j * 16 + 0x13]) >> 8;
                    }
                    h = (u16 *)(data + 2);
                    p->resolution = h[0];
                    p->tempo = h[1];
                    goto done;
                }
            }
        }
    }
    i = -1;
done:
    return i;
}
