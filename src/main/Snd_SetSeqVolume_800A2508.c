#include "ctx.h"
#include "sound.h"

typedef struct StructB4EA0 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 padF;
} StructB4EA0;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern u8 *D_800B4EA4;
extern StructB4EA0 *D_800B4EA0_sndChannel;

extern void Snd_UpdateVoiceVolume_800A09E0(u16, SndVoice *);

s16 Snd_SetSeqVolume_800A2508(s16 arg0, s16 arg1) {
    u16 ret;
    SndSeq *p;
    SndVoice *e;
    u32 base;
    u16 i;
    u16 state;
    s16 idx;

    p = D_800F5B80_sndSeqs;
    if (arg0 < 0x18) {
        if (arg1 < 0x80) {
            p += arg0;
            if (p->loaded != 0) {
                D_800B4EA4 = p->data;
                ret = *D_800B4EA4;
                *D_800B4EA4 = arg1;
                D_800B4EA0_sndChannel = (StructB4EA0 *) (p->data + 0x10);
                for (i = 0; i < 0x10; i++) {
                    D_800B4EA0_sndChannel->unkE = (D_800B4EA0_sndChannel->unk3 * arg1) >> 7;
                    D_800B4EA0_sndChannel++;
                }
                i = 0;
                base = (u32) D_800E08B0_sndVoices;
                state = 1;
                idx = arg0;
                for (; i < 0x18; i++) {
                    e = (SndVoice *) (i * sizeof(SndVoice) + base);
                    if (e->active == state && e->bank == p->bank && e->isSE == 0 && e->seq == idx) {
                        Snd_UpdateVoiceVolume_800A09E0(i, e);
                    }
                }
            } else {
                ret = 0xFFFF;
            }
        } else {
            ret = 0xFFFF;
        }
    } else {
        ret = 0xFFFF;
    }
    return ret;
}
