#include "ctx.h"

extern u16 D_8016E370_sndVoices[][0x33];

s16 Snd_VoiceSpuVolume_80126704(u8 arg0, u8 arg1) {
    s32 temp;
    s16 tmp;
    s16 val;
    u16 flag;

    temp = D_8016E370_sndVoices[arg0][0x14] * D_8016E370_sndVoices[arg0][0x15];
    temp = temp * D_8016E370_sndVoices[arg0][0x16];
    temp = temp * D_8016E370_sndVoices[arg0][0x17];
    tmp = ((temp >> 14) * D_8016E370_sndVoices[arg0][arg1 + 0x18]) >> 7;
    flag = D_8016E370_sndVoices[arg0][0x25];
    val = tmp;
    if (flag != 0) {
        val = (tmp >> 7) | (flag << 8);
    }
    return val;
}
