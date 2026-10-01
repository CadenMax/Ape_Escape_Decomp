#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];

void Snd_EvTempo_80130358(u8 index) {
    SndSeq *entry = D_8017EBB8_sndSeqs;
    u8 *ptr;

    entry = &entry[index];
    ptr = entry->data + entry->pos;
    entry->tempo = (ptr[3] << 8) | ptr[2];
    entry->pos += 4;
}
