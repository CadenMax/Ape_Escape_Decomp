#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];

void Snd_EvTempo_8009EC64(u8 index) {
    SndSeq *entry = D_800F5B80;
    u8 *ptr;

    entry = &entry[index];
    ptr = entry->data + entry->pos;
    entry->tempo = (ptr[3] << 8) | ptr[2];
    entry->pos += 4;
}
