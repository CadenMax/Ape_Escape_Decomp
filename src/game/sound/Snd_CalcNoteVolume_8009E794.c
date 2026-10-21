#include "ctx.h"
#include "sound.h"

typedef struct UnkA8 {
    u8 lastTone;                        // low 7 bits = last tone index; bit 7 clears singleTone; 0xFF = one tone picked by key - program[6] (Snd_EvNoteOn)
    u8 volume;                          // program volume (SndVoice.volProg)
} UnkA8;

extern SndChannel *D_800B4EA0_sndChannel;
extern UnkA8 *D_800B4EA8_sndProgram;
extern SndTone *D_800B4EB0_sndTone;
extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800E1920_sndVelocityTable;
extern u8 D_800B4250_panTable[];

u16 Snd_CalcNoteVolume_8009E794(u8 seq, u8 pan, u8 side) {
    SndSeq *p;
    s32 vol;
    s16 tmp;
    u16 val;

    p = D_800F5B80_sndSeqs;
    p += seq;
    vol = D_800B4EA0_sndChannel->outVol * D_800B4EA8_sndProgram->volume *
           D_800E1920_sndVelocityTable[p->data2 + 2] * D_800B4EB0_sndTone->volume;
    tmp = ((vol >> 14) * D_800B4250_panTable[side + ((pan >> 1) & 0x7E)]) >> 7;
    val = tmp;

    if (D_800B4EB0_sndTone->volMode != 0) {
        val = (tmp >> 7) | (D_800B4EB0_sndTone->volMode << 8);
    }

    return val;
}
