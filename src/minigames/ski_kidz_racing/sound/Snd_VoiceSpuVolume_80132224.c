#include "ctx.h"

extern u16 D_8017DB30_sndVoices[][0x33];

s16 Snd_VoiceSpuVolume_80132224(u8 voice, u8 side) {
    s32 tmp;
    s16 val;
    u16 f;

    tmp = (D_8017DB30_sndVoices[voice][0x14] * D_8017DB30_sndVoices[voice][0x15] * D_8017DB30_sndVoices[voice][0x16] * D_8017DB30_sndVoices[voice][0x17]) >> 14;
    val = (tmp * D_8017DB30_sndVoices[voice][side + 0x18]) >> 7;
    f = D_8017DB30_sndVoices[voice][0x25];
    if (f != 0) {
        val = (val >> 7) | (f << 8);
    }

    return val;
}
