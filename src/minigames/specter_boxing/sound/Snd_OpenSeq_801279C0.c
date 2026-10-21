#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndBank D_8016ED00_sndBanks[];
extern SndVoice D_8016E370_sndVoices[];
extern u8 *D_8016F3D4_sndSeqData;

s16 Snd_OpenSeq_801279C0(s16 id, u8 *data) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    s16 i;
    u8 j;
    u16 *h;

    // gotos: the shared fail/end exit and the found block placed inside the retry loop
    // set the block layout; early returns and structured loops move them, needed for the byte match
    if (((s32)data & 3) != 0) {
        goto fail;
    }

    i = -1;

    if (id & 0xFF80) {
        goto end;
    }

    if (*(s32 *)(data + 0xC) != 0x71735353) {
        goto end;
    }

    for (i = 0; i < 0x18; i++, p++) {
        if ((*(s32 *)&p->loaded & 0xFF00FF) == 0) {
            goto found;
        }
    }

    p -= 0x18;
    i = 0;
loop:
    if (p->loaded != 0) {
        goto next;
    }

    if (p->seActive == 0) {
        goto found;
    }

    if (p->seDone == 0) {
        goto next;
    }

    for (j = 0; j < 0x18; j++) {
        if (D_8016E370_sndVoices[j].seq == i && D_8016E370_sndVoices[j].sustain == 1) {
            goto next;
        }
    }
found:
    if (D_8016ED00_sndBanks[id].used == 0) {
        goto fail;
    }

    p->seActive = 0;
    p->sePlaying = 0;
    D_8016F3D4_sndSeqData = data;
    p->loaded = 1;
    p->wait = 0;
    p->data = data;
    p->pos = 0x110;
    p->status = D_8016F3D4_sndSeqData[0x110];
    p->data1 = D_8016F3D4_sndSeqData[p->pos + 1];
    p->data2 = D_8016F3D4_sndSeqData[p->pos + 2];
    p->runStatus = p->status;
    p->bank = id;

    for (j = 0; j < 0x10; j++) {
        D_8016F3D4_sndSeqData[j * 16 + 0x1E] = (D_8016F3D4_sndSeqData[0] * D_8016F3D4_sndSeqData[j * 16 + 0x13]) >> 8;
    }

    h = (u16 *)(data + 2);
    p->resolution = h[0];
    p->tempo = h[1];
    goto end;
next:
    i++;
    p++;

    if (i < 0x18) {
        goto loop;
    }
fail:
    i = -1;
end:
    return i;
}
