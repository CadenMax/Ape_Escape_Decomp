#include "ctx.h"
#include "sound.h"

typedef struct Unk0F40 {
    u8 lastTone;                        // low 7 bits = last tone index (tones 0..n); bit 7 clears singleTone; 0xFF = one tone picked by key - program[6] (Snd_EvNoteOn)
    u8 volume;                          // program volume (SndVoice.volProg)
} Unk0F40;

extern SndChannel *D_80170F4C_sndChannel;
extern Unk0F40 *D_80170F40_sndProgram;
extern SndTone *D_80170F44_sndTone;
extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_8016F3E0_sndVelocityTable;
extern u8 D_801358CC_panTable[];

u16 Snd_CalcNoteVolume_80124368(u8 seq, u8 pan, u8 side) {
    SndSeq *p;
    s32 temp;
    s16 tmp;
    u16 val;

    p = D_8016F3F8_sndSeqs;
    p += seq;
    temp = D_80170F4C_sndChannel->outVol * D_80170F40_sndProgram->volume *
           D_8016F3E0_sndVelocityTable[p->data2 + 2] * D_80170F44_sndTone->volume;
    tmp = ((temp >> 14) * D_801358CC_panTable[side + ((pan >> 1) & 0x7E)]) >> 7;
    val = tmp;

    if (D_80170F44_sndTone->volMode != 0) {
        val = (tmp >> 7) | (D_80170F44_sndTone->volMode << 8);
    }

    return val;
}
