#include "ctx.h"
#include "sound.h"

typedef struct S700 {
    u8 unk0[2];
    u8 unk2;
} S700;

extern SndTone *D_80180704_sndTone;
extern S700 *D_80180700_sndProgram;
extern SndChannel *D_8018070C_sndChannel;
extern u8 D_8013FB00_sndPanCurve[];

// mode 4 = use the tone's own pan, else the pan curve of tone, program and channel pans; `mode` is reused for the result.
u8 Snd_CalcPan_8012FF58(u8 mode, u8 tone) {
    D_80180704_sndTone += tone;

    if (mode == 4) {
        mode = D_80180704_sndTone->pan;
    } else {
        mode = D_8013FB00_sndPanCurve[(D_8013FB00_sndPanCurve[(D_80180704_sndTone->pan >> 2) + ((D_80180700_sndProgram->unk2 >> 2) << 5)] >> 2) + ((D_8018070C_sndChannel->pan >> 2) << 5)];
    }

    D_80180704_sndTone -= tone;
    return mode;
}
