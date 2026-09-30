#include "ctx.h"
#include "sound.h"

typedef struct E1240 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E1240;

extern SndSeq D_8016F3F8[];
extern E1240 D_8016ED00[];
extern SndVoice D_8016E370[];
extern u8 *D_8016F3D4;

s16 Snd_OpenSeq_801279C0(s16 id, u8 *data) {
    SndSeq *p = D_8016F3F8;
    s16 i;
    u8 j;
    u16 *h;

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
        if (D_8016E370[j].seq == i && D_8016E370[j].sustain == 1) {
            goto next;
        }
    }
found:
    if (D_8016ED00[id].unk0 == 0) {
        goto fail;
    }
    p->seActive = 0;
    p->sePlaying = 0;
    D_8016F3D4 = data;
    p->loaded = 1;
    p->wait = 0;
    p->data = data;
    p->pos = 0x110;
    p->status = D_8016F3D4[0x110];
    p->data1 = D_8016F3D4[p->pos + 1];
    p->data2 = D_8016F3D4[p->pos + 2];
    p->runStatus = p->status;
    p->bank = id;
    for (j = 0; j < 0x10; j++) {
        D_8016F3D4[j * 16 + 0x1E] = (D_8016F3D4[0] * D_8016F3D4[j * 16 + 0x13]) >> 8;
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
