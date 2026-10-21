#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 unk0[16];
} Struct101134;

extern SndCtl D_801806C0_sndCtl;
extern Struct101134 D_80101134_spuDummyBlock;
extern SpuRegs *D_8017EBB4_spuRegs;
extern void *D_8017EB80_spuDmaMadr;
extern void *D_8017EB84_spuDmaBcr;
extern void *D_8017EB88_spuDmaChcr;
extern volatile u32 *D_8017EB8C_dmaDpcr;
extern void *D_8017EB90_spuDelayReg;
extern u16 D_8017DB30_sndVoices[0x18][0x33];
// SndBank[0x7F] (sound.h), cleared word by word; the struct type changes the index arithmetic
extern u32 D_8017E4C0_sndBanks[0x7F][3];

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void Snd_SetDmaCallback_80131E9C(void *arg0);
extern void *OpenEvent(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void EnableEvent(void *arg0);
extern void Snd_SpinDelay_8012EFB0(s32 arg0);
extern void Snd_QueueSpuWrite_80133004(void *arg0, s32 arg1, s32 arg2);
extern s16 Snd_GetDmaBusy_801331F8(void);

void Snd_Init_80132B98(void) {
    SndCtl *ctl;
    Struct101134 buf;
    u16 *p;
    void *tmp;
    u16 i;
    u16 j;

    ctl = &D_801806C0_sndCtl;
    p = (u16 *)0x1F801C00;
    buf = D_80101134_spuDummyBlock;

    for (i = 0; i < 0x100; i++) {
        p[i] = 0;
    }

    D_8017EBB4_spuRegs = (SpuRegs *)0x1F801C00;
    D_8017EB80_spuDmaMadr = (void *)0x1F8010C0;
    D_8017EB84_spuDmaBcr = (void *)0x1F8010C4;
    D_8017EB88_spuDmaChcr = (void *)0x1F8010C8;
    D_8017EB8C_dmaDpcr = (volatile u32 *)0x1F8010F0;
    D_8017EB90_spuDelayReg = (void *)0x1F801014;
    D_8017EBB4_spuRegs->xferCtrl = 4;

    EnterCriticalSection();
    Snd_SetDmaCallback_80131E9C((void *)((u8 *)Snd_SetDmaCallback_80131E9C + 0x24));
    tmp = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
    ctl->spuEvent = tmp;
    EnableEvent(tmp);
    ExitCriticalSection();

    *D_8017EB8C_dmaDpcr |= 0xB0000;
    ctl->seVoiceMax = 8;
    ctl->voices = 0;
    ctl->seVoices = 0;
    ctl->rate = 0x3C;
    D_8017EBB4_spuRegs->ctrl = 0xC000;
    Snd_SpinDelay_8012EFB0(2);

    Snd_QueueSpuWrite_80133004(&buf, 0x1010, 0x10);

    while (Snd_GetDmaBusy_801331F8() != 0) {
        ;
    }

    for (i = 0; i < 0x18; i++) {
        D_8017EBB4_spuRegs->voice[i].volL = 0;
        D_8017EBB4_spuRegs->voice[i].volR = 0;
        D_8017EBB4_spuRegs->voice[i].pitch = 0x1000;
        D_8017EBB4_spuRegs->voice[i].addr = 0x1010;
        D_8017EBB4_spuRegs->voice[i].adsr1 = 0;
        D_8017EBB4_spuRegs->voice[i].adsr2 = 0;
    }

    D_8017EBB4_spuRegs->keyOnLo = 0xFFFF;
    D_8017EBB4_spuRegs->keyOnHi = 0xFF;
    Snd_SpinDelay_8012EFB0(4);
    D_8017EBB4_spuRegs->keyOffLo = 0xFFFF;
    D_8017EBB4_spuRegs->keyOffHi = 0xFF;

    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x32; j++) {
            D_8017DB30_sndVoices[i][j] = 0;
        }
    }

    for (i = 0; i < 0x7F; i++) {
        for (j = 0; j < 3; j++) {
            D_8017E4C0_sndBanks[i][j] = 0;
        }
    }

    for (i = 0; i < 0x18; i++) {
        D_8017DB30_sndVoices[i][0x27] = 0x78;
    }
}
