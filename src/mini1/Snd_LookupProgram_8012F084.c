#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
} Hdr;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern s32 *D_8017EBB0_sndBankHeader;
extern u8 *D_8017EB94_sndSeqData;
extern u16 *D_8017EB98_sndProgramTable;
extern SndChannel *D_8018070C_sndChannel;
extern u8 *D_80180708;
extern u8 *D_80180700_sndProgram;
extern u8 *D_80180704_sndTone;

u8 Snd_LookupProgram_8012F084(u8 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_8017EBB8_sndSeqs;
    p = &p[ch];
    ctrl = &D_801806C0_sndCtl;
    if ((*(u32 *)&p->loaded & 0xFF00FF00) == 0x01000000) {
        h = D_8017EBB0_sndBankHeader + 8;
        if (*h != -1) {
            base = ctrl->bank;
            D_80180700_sndProgram = base + *h + (D_8017EB98_sndProgramTable[D_8017EB94_sndSeqData[p->pos + 3] + 0xC9] + 0x190);
            { u16 *q = &D_8017EB98_sndProgramTable[D_8017EB94_sndSeqData[p->pos + 3] + 0xC9];
            D_80180708 = base + *h;
            D_8018070C_sndChannel = (SndChannel *)(base + *h + (ch * 16 + 16));
            D_80180704_sndTone = (u8 *)(*q + (s32)(base + *h)) + 0x198; }
            ch = 1;
            goto end;
        }
    }
    k = p->status & 0xF;
    if (p->status < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_8017EB94_sndSeqData);
        if (D_8017EB98_sndProgramTable[e[0x12] + 1] == 0xFFFF || D_8017EB98_sndProgramTable[0] < e[0x12] || *(D_8017EBB0_sndBankHeader + 4) == -1) {
            ch = 0;
            goto end;
        }
    }
    ch = 1;

    { u8 *e2;
    D_80180700_sndProgram = (u8 *)(*(D_8017EBB0_sndBankHeader + 4) + (s32)ctrl->bank + D_8017EB98_sndProgramTable[(e2 = (u8 *)(k * 16 + (s32)D_8017EB94_sndSeqData))[0x12] + 1]);
    { u16 *q = &D_8017EB98_sndProgramTable[e2[0x12] + 1];
    D_80180708 = p->data;
    D_8018070C_sndChannel = (SndChannel *)(p->data + (k * 16 + 16));
    D_80180704_sndTone = (u8 *)(*(D_8017EBB0_sndBankHeader + 4) + (s32)ctrl->bank + *q + 8); } }
end:
    return ch;
}
