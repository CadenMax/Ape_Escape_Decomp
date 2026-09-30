#include "ctx.h"
#include "sound.h"

typedef struct StructB4EA0 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    u8 unkE;
} StructB4EA0;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern u8 *D_800B4EA4;
extern StructB4EA0 *D_800B4EA0_sndChannel;

extern void Snd_UpdateVoiceVolume_800A09E0(u16, SndVoice *);

void Snd_SetChannelVolume_800A10F8(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *sp;
    u32 base;
    SndVoice *ep;
    u16 i;
    u16 state;

    sp = D_800F5B80_sndSeqs;
    sp += arg0;
    base = (u32) D_800E08B0_sndVoices;
    D_800B4EA4 = sp->data;
    D_800B4EA0_sndChannel = (StructB4EA0 *) (sp->data + (arg1 * 0x10 + 0x10));
    D_800B4EA0_sndChannel->unk3 = arg2;
    D_800B4EA0_sndChannel->unkE = (arg2 * *D_800B4EA4) >> 7;
    i = 0;
    state = 1;
    for (; i < 0x18; i++) {
        ep = (SndVoice *) (i * sizeof(SndVoice) + base);
        if (ep->active == state && ep->isSE == 0 && ep->bank == sp->bank &&
            ep->seq == arg0 && ep->midiCh == arg1) {
            Snd_UpdateVoiceVolume_800A09E0(i, ep);
        }
    }
}
