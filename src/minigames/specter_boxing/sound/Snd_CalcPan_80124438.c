#include "ctx.h"
#include "sound.h"

typedef struct Unk170F40 {
    u8 lastTone;                        // low 7 bits = last tone index (tones 0..n); bit 7 clears singleTone; 0xFF = one tone picked by key - program[6] (Snd_EvNoteOn)
    u8 volume;                          // program volume (SndVoice.volProg)
    u8 pan;                             // program pan, combined with the tone and channel pan
} Unk170F40;

extern SndTone *D_80170F44_sndTone;
extern Unk170F40 *D_80170F40_sndProgram;
extern SndChannel *D_80170F4C_sndChannel;
extern u8 D_801354CC_sndPanCurve[];

s32 Snd_CalcPan_80124438(s32 arg0, s32 tone) {
    SndTone *p;

    p = D_80170F44_sndTone + (tone & 0xFF);
    D_80170F44_sndTone = p;

    if ((arg0 & 0xFF) == 4) {
        arg0 = p->pan;
    } else {
        arg0 = D_801354CC_sndPanCurve[(D_801354CC_sndPanCurve[(p->pan >> 2) + ((D_80170F40_sndProgram->pan >> 2) << 5)] >> 2) + ((D_80170F4C_sndChannel->pan >> 2) << 5)];
    }

    D_80170F44_sndTone = D_80170F44_sndTone - (tone & 0xFF);
    return arg0 & 0xFF;
}
