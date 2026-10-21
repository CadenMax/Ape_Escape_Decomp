#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern SndBankHdr *D_8017EBB0_sndBankHeader;
extern u8 *D_8017EB94_sndSeqData;
extern u16 *D_8017EB98_sndProgramTable;
extern SndChannel *D_8018070C_sndChannel;
extern u8 *D_80180708_sndCurData;
extern u8 *D_80180700_sndProgram;
extern SndTone *D_80180704_sndTone;

// `seq` is a SndSeq slot index (Snd_Tick passes curSeq); it is reused for the 0/1 result.
u8 Snd_LookupProgram_8012F084(u8 seq) {
    SndSeq *p;
    SndCtl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    ctrl = &D_801806C0_sndCtl;

    if ((*(u32 *)&p->loaded & 0xFF00FF00) == 0x01000000) {
        h = &D_8017EBB0_sndBankHeader->seProgOff;
        if (*h != -1) {
            base = ctrl->bank;
            D_80180700_sndProgram = base + *h + (D_8017EB98_sndProgramTable[D_8017EB94_sndSeqData[p->pos + 3] + 0xC9] + 0x190);
            { u16 *q = &D_8017EB98_sndProgramTable[D_8017EB94_sndSeqData[p->pos + 3] + 0xC9];
            D_80180708_sndCurData = base + *h;
            D_8018070C_sndChannel = (SndChannel *)(base + *h + (seq * 16 + 16));
            D_80180704_sndTone = (SndTone *)((u8 *)(*q + (s32)(base + *h)) + 0x198); }
            seq = 1;
            goto end;
        }
    }

    k = p->status & 0xF;

    if (p->status < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_8017EB94_sndSeqData);
        if (D_8017EB98_sndProgramTable[e[0x12] + 1] == 0xFFFF || D_8017EB98_sndProgramTable[0] < e[0x12] || D_8017EBB0_sndBankHeader->progOff == -1) {
            seq = 0;
            goto end;
        }
    }

    seq = 1;

    { u8 *e2;
    D_80180700_sndProgram = (u8 *)(D_8017EBB0_sndBankHeader->progOff + (s32)ctrl->bank + D_8017EB98_sndProgramTable[(e2 = (u8 *)(k * 16 + (s32)D_8017EB94_sndSeqData))[0x12] + 1]);
    { u16 *q = &D_8017EB98_sndProgramTable[e2[0x12] + 1];
    D_80180708_sndCurData = p->data;
    D_8018070C_sndChannel = (SndChannel *)(p->data + (k * 16 + 16));
    D_80180704_sndTone = (SndTone *)(u8 *)(D_8017EBB0_sndBankHeader->progOff + (s32)ctrl->bank + *q + 8); } }
end:
    return seq;
}
