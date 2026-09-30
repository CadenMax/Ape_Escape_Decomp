#include "ctx.h"
#include "sound.h"

typedef struct Struct8018070C {
    char unk0[2];
    u8 unk2;
    char unk3[7];
    u8 unkA;
    u8 unkB;
} Struct8018070C;

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_8017EB94_sndSeqData;
extern Struct8018070C *D_8018070C_sndChannel;

void Snd_EvProgramChange_801303A4(u8 arg0) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    if (p->sePlaying == 0) {
        D_8018070C_sndChannel->unk2 = D_8017EB94_sndSeqData[p->pos + 1];
        D_8018070C_sndChannel->unkA = 0x40;
        D_8018070C_sndChannel->unkB = 0x40;
    }
    p->pos = p->pos + 2;
}
