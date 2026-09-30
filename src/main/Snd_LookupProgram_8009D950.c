#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
} Hdr;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndCtl D_800F7680_sndCtl;
extern s32 *D_800E1930_sndBankHeader;
extern u8 *D_800E1914_sndSeqData;
extern u16 *D_800E1918_sndProgramTable;
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 *D_800B4EA4;
extern u8 *D_800B4EA8_sndProgram;
extern u8 *D_800B4EB0_sndTone;

u8 Snd_LookupProgram_8009D950(u8 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_800F5B80_sndSeqs;
    p = &p[ch];
    ctrl = &D_800F7680_sndCtl;
    if ((*(u32 *)&p->loaded & 0xFF00FF00) == 0x01000000) {
        h = D_800E1930_sndBankHeader + 8;
        if (*h != -1) {
            base = ctrl->bank;
            D_800B4EA8_sndProgram = base + *h + (D_800E1918_sndProgramTable[D_800E1914_sndSeqData[p->pos + 3] + 0xC9] + 0x190);
            { u16 *q = &D_800E1918_sndProgramTable[D_800E1914_sndSeqData[p->pos + 3] + 0xC9];
            D_800B4EA4 = base + *h;
            D_800B4EA0_sndChannel = (SndChannel *)(base + *h + (ch * 16 + 16));
            D_800B4EB0_sndTone = (u8 *)(*q + (s32)(base + *h)) + 0x198; }
            ch = 1;
            goto end;
        }
    }
    if (p->playing == 0 || p->sePlaying == 1) {
        return 0;
    }
    k = p->status & 0xF;
    if (p->status < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_800E1914_sndSeqData);
        if (D_800E1918_sndProgramTable[e[0x12] + 1] == 0xFFFF || D_800E1918_sndProgramTable[0] < e[0x12] || *(D_800E1930_sndBankHeader + 4) == -1) {
            ch = 0;
            goto end;
        }
    }
    ch = 1;

    { u8 *e2;
    D_800B4EA8_sndProgram = (u8 *)(*(D_800E1930_sndBankHeader + 4) + (s32)ctrl->bank + D_800E1918_sndProgramTable[(e2 = (u8 *)(k * 16 + (s32)D_800E1914_sndSeqData))[0x12] + 1]);
    { u16 *q = &D_800E1918_sndProgramTable[e2[0x12] + 1];
    D_800B4EA4 = p->data;
    D_800B4EA0_sndChannel = (SndChannel *)(p->data + (k * 16 + 16));
    D_800B4EB0_sndTone = (u8 *)(*(D_800E1930_sndBankHeader + 4) + (s32)ctrl->bank + *q + 8); } }
end:
    return ch;
}
