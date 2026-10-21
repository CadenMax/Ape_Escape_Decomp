#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndBank D_8017E4C0_sndBanks[];
extern SndVoice D_8017DB30_sndVoices[];
extern u8 *D_8017EB94_sndSeqData;

s16 Snd_OpenSeq_801334E0(s16 id, u8 *data) {
    SndSeq *p = D_8017EBB8_sndSeqs;
    s16 i;
    u8 j;
    u16 *h;

    if (((s32)data & 3) != 0) {
        goto fail;
    }

    if ((id & 0xFF80) || *(s32 *)(data + 0xC) != 0x71735353) {
        i = -1;
        goto done;
    }

    for (i = 0; i < 0x18; i++, p++) {
        if ((*(s32 *)&p->loaded & 0xFF00FF) == 0) {
            // jumps into the second loop's claim code; needed for the byte match
            goto found;
        }
    }

    p -= 0x18;
    i = 0;

    do {
        if (p->loaded != 0) {
            continue;
        }

        if (p->seActive != 0) {
            if (p->seDone == 0) {
                continue;
            }

            for (j = 0; j < 0x18; j++) {
                if (D_8017DB30_sndVoices[j].seq == i && D_8017DB30_sndVoices[j].sustain == 1) {
                    goto next;
                }
            }
        }

    found:
        if (D_8017E4C0_sndBanks[id].used == 0) {
            goto fail;
        }

        p->seActive = 0;
        p->sePlaying = 0;
        D_8017EB94_sndSeqData = data;
        p->loaded = 1;
        p->wait = 0;
        p->data = data;
        p->pos = 0x110;
        p->status = D_8017EB94_sndSeqData[0x110];
        p->data1 = D_8017EB94_sndSeqData[p->pos + 1];
        p->data2 = D_8017EB94_sndSeqData[p->pos + 2];
        p->runStatus = p->status;
        p->bank = id;

        for (j = 0; j < 0x10; j++) {
            D_8017EB94_sndSeqData[j * 16 + 0x1E] = (D_8017EB94_sndSeqData[0] * D_8017EB94_sndSeqData[j * 16 + 0x13]) >> 8;
        }

        h = (u16 *)(data + 2);
        p->resolution = h[0];
        p->tempo = h[1];
        goto done;
    next:;
    } while (p++, ++i < 0x18);
fail:
    i = -1;
done:
    return i;
}
