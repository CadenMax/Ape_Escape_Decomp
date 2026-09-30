#include "ctx.h"
#include "sound.h"

typedef struct Elem {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 unkF;
} Elem;

typedef struct StructB {
    u8 unk0;
    u8 pad1[0xF];
    Elem unk10[1];
} StructB;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern StructB *D_80180708;
extern Elem *D_8018070C_sndChannel;

extern void Snd_UpdateVoiceVolume_801320C0(u8);

void Snd_SetChannelVolume_801327D0(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *a;
    SndVoice *c;
    u8 i;

    a = D_8017EBB8_sndSeqs;
    a = &a[arg0];
    D_80180708 = (StructB *)a->data;
    D_8018070C_sndChannel = &((StructB *)a->data)->unk10[arg1];
    D_8018070C_sndChannel->unk3 = arg2;
    D_8018070C_sndChannel->unkE = (arg2 * D_80180708->unk0) >> 7;

    for (i = 0; i < 0x18; i++) {
        c = &D_8017DB30_sndVoices[i];
        if (c->active == 1 && c->isSE == 0 && c->bank == a->bank && c->seq == arg0 && c->midiCh == arg1) {
            Snd_UpdateVoiceVolume_801320C0(i);
        }
    }
}
