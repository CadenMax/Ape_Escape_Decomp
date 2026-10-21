#include "ctx.h"
#include "sound.h"

typedef struct Struct4EA8 {
    u8 unk0[2];
    u8 pan;                             // program pan, combined with the tone and channel pan
} Struct4EA8;

extern SndTone *D_800B4EB0_sndTone;
extern Struct4EA8 *D_800B4EA8_sndProgram;
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 D_800B3E50_sndPanCurve[];

s32 Snd_CalcPan_8009E864(s32 arg0, s32 toneIdx) {
    SndTone *p;

    p = D_800B4EB0_sndTone + (toneIdx & 0xFF);
    D_800B4EB0_sndTone = p;

    if ((arg0 & 0xFF) == 4) {
        arg0 = p->pan;
    } else {
        arg0 = D_800B3E50_sndPanCurve[(D_800B3E50_sndPanCurve[(p->pan >> 2) + ((D_800B4EA8_sndProgram->pan >> 2) << 5)] >> 2) + ((D_800B4EA0_sndChannel->pan >> 2) << 5)];
    }

    D_800B4EB0_sndTone = D_800B4EB0_sndTone - (toneIdx & 0xFF);
    return arg0 & 0xFF;
}
