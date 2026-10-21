#include "ctx.h"
#include "sound.h"

typedef struct SlotEntry {
    u8 unk0[0x10];
} SlotEntry;

extern SndSeq D_800F5B80_sndSeqs[];

s16 Snd_GetChannelProgram_800A31B8(s16 seq, s16 ch, s16 arg2) {
    SndSeq *p;
    s16 ret;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    if (arg2 == 0 && p->loaded != 0 && ch >= 0 && ch < 0x10) {
        ret = ((u8 *)&((SlotEntry *)p->data)[ch])[0x12];
        if (ret == 0xFF) {
            ret = -1;
        }
    } else {
        ret = -1;
    }

    return ret;
}
