#include "ctx.h"
#include "sound.h"

typedef struct Unk0F40 {
    u8 unk0;
    u8 unk1;
} Unk0F40;

typedef struct Unk0F44 {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
} Unk0F44;

typedef struct Unk0F4C {
    u8 pad0[0xE];
    u8 unkE;
} Unk0F4C;

extern Unk0F4C *D_80170F4C_sndChannel;
extern Unk0F40 *D_80170F40_sndProgram;
extern Unk0F44 *D_80170F44_sndTone;
extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_8016F3E0_sndVelocityTable;
extern u8 D_801358CC_panTable[];

u16 Snd_CalcNoteVolume_80124368(u8 seq, u8 arg1, u8 arg2) {
    SndSeq *p;
    s32 temp;
    s16 tmp;
    u16 val;

    p = D_8016F3F8_sndSeqs;
    p += seq;
    temp = D_80170F4C_sndChannel->unkE * D_80170F40_sndProgram->unk1 *
           D_8016F3E0_sndVelocityTable[p->data2 + 2] * D_80170F44_sndTone->unkB;
    tmp = ((temp >> 14) * D_801358CC_panTable[arg2 + ((arg1 >> 1) & 0x7E)]) >> 7;
    val = tmp;
    if (D_80170F44_sndTone->unkA != 0) {
        val = (tmp >> 7) | (D_80170F44_sndTone->unkA << 8);
    }
    return val;
}
