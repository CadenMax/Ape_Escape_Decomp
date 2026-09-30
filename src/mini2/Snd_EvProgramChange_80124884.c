#include "ctx.h"
#include "sound.h"

typedef struct Struct80170F4C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[7];
    u8 unkA;
    u8 unkB;
} Struct80170F4C;

extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_8016F3D4_sndSeqData;
extern Struct80170F4C *D_80170F4C_sndChannel;

void Snd_EvProgramChange_80124884(u8 arg0) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    if (p->sePlaying == 0) {
        D_80170F4C_sndChannel->unk2 = D_8016F3D4_sndSeqData[p->pos + 1];
        D_80170F4C_sndChannel->unkA = 0x40;
        D_80170F4C_sndChannel->unkB = 0x40;
    }
    p->pos = p->pos + 2;
}
