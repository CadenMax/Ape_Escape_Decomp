#include "ctx.h"

typedef struct Unk80180704 {
    u8 unk0;
    u8 unk1;
    u8 pad[14];
} Unk80180704;

extern Unk80180704 *D_80180704_sndTone;

u8 Snd_ToneKeyInRange_8012FD08(u8 arg0, u8 tone, u8 key) {
    if (arg0 == 0xFF) {
        arg0 = 1;
    } else {
        D_80180704_sndTone += tone;
        arg0 = 0;
        if (key >= D_80180704_sndTone->unk0) {
            arg0 = (D_80180704_sndTone->unk1 < key) ^ 1;
        }
        D_80180704_sndTone -= tone;
    }
    return arg0;
}
