#include "ctx.h"

typedef struct Unk80180704 {
    u8 unk0;
    u8 unk1;
    u8 pad[14];
} Unk80180704;

extern Unk80180704 *D_80180704_sndTone;

u8 Snd_ToneKeyInRange_8012FD08(u8 arg0, u8 arg1, u8 arg2) {
    if (arg0 == 0xFF) {
        arg0 = 1;
    } else {
        D_80180704_sndTone += arg1;
        arg0 = 0;
        if (arg2 >= D_80180704_sndTone->unk0) {
            arg0 = (D_80180704_sndTone->unk1 < arg2) ^ 1;
        }
        D_80180704_sndTone -= arg1;
    }
    return arg0;
}
