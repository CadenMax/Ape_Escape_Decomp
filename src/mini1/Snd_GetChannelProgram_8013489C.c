#include "ctx.h"
#include "sound.h"

typedef struct SlotEntry {
    u8 unk0[0x10];
} SlotEntry;

extern SndSeq D_8017EBB8_sndSeqs[];

s16 Snd_GetChannelProgram_8013489C(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    if (arg2 == 0 && p->loaded != 0 && arg1 >= 0 && arg1 < 0x10) {
        ret = ((u8 *)&((SlotEntry *)p->data)[arg1])[0x12];
        if (ret == 0xFF) {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}
