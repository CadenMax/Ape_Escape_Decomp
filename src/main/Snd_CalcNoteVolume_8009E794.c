#include "ctx.h"
#include "sound.h"

typedef struct UnkA0 {
    u8 pad0[0xE];
    u8 unkE;
} UnkA0;

typedef struct UnkA8 {
    u8 unk0;
    u8 unk1;
} UnkA8;

typedef struct UnkB0 {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
} UnkB0;

extern UnkA0 *D_800B4EA0_sndChannel;
extern UnkA8 *D_800B4EA8_sndProgram;
extern UnkB0 *D_800B4EB0_sndTone;
extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800E1920;
extern u8 D_800B4250_panTable[];

u16 Snd_CalcNoteVolume_8009E794(u8 arg0, u8 arg1, u8 arg2) {
    SndSeq *p;
    s32 temp;
    s16 tmp;
    u16 val;

    p = D_800F5B80_sndSeqs;
    p += arg0;
    temp = D_800B4EA0_sndChannel->unkE * D_800B4EA8_sndProgram->unk1 *
           D_800E1920[p->data2 + 2] * D_800B4EB0_sndTone->unkB;
    tmp = ((temp >> 14) * D_800B4250_panTable[arg2 + ((arg1 >> 1) & 0x7E)]) >> 7;
    val = tmp;
    if (D_800B4EB0_sndTone->unkA != 0) {
        val = (tmp >> 7) | (D_800B4EB0_sndTone->unkA << 8);
    }
    return val;
}
