#include "ctx.h"
#include "sound.h"

typedef struct Struct800B4EA0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[7];
    u8 unkA;
    u8 unkB;
} Struct800B4EA0;

extern SndSeq D_800F5B80_sndSeqs[];
extern s32 D_800E1914_sndSeqData;
extern Struct800B4EA0 *D_800B4EA0_sndChannel;

void Snd_EvProgramChange_8009ECB0(u8 arg0) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    if (p->sePlaying == 0) {
        D_800B4EA0_sndChannel->unk2 = ((u8 *)p->pos + D_800E1914_sndSeqData)[1];
        D_800B4EA0_sndChannel->unkA = 0x40;
        D_800B4EA0_sndChannel->unkB = 0x40;
    }
    p->pos = p->pos + 2;
}
