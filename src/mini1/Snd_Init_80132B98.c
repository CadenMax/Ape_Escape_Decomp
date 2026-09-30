#include "ctx.h"
#include "sound.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} SpuVoice;

typedef struct {
    SpuVoice voice[24];
    u8 pad180[8];
    u16 unk188;
    u16 unk18A;
    u16 unk18C;
    u16 unk18E;
    u8 pad190[0x1A];
    u16 unk1AA;
    u16 unk1AC;
} SpuRegs;

typedef struct {
    u8 unk0[16];
} Struct101134;

extern SndCtl D_801806C0_sndCtl;
extern Struct101134 D_80101134_spuSilentBlock;
extern SpuRegs *D_8017EBB4_spuRegs;
extern void *D_8017EB80_spuDmaMadr;
extern void *D_8017EB84_spuDmaBcr;
extern void *D_8017EB88_spuDmaChcr;
extern volatile u32 *D_8017EB8C_dmaDpcr;
extern void *D_8017EB90_spuDelayReg;
extern u16 D_8017DB30_sndVoices[0x18][0x33];
extern u32 D_8017E4C0_sndBanks[0x7F][3];

extern void func_80129058(void);
extern void func_80129068(void);
extern void Snd_SetDmaCallback_80131E9C(void *arg0);
extern void *func_80134E04(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_80134E24(void *arg0);
extern void Snd_SpinDelay_8012EFB0(s32 arg0);
extern void Snd_QueueSpuWrite_80133004(void *arg0, s32 arg1, s32 arg2);
extern s16 Snd_GetDmaBusy_801331F8(void);

void Snd_Init_80132B98(void) {
    SndCtl *ctl;
    Struct101134 sp10;
    u16 *p;
    void *tmp;
    u16 i;
    u16 j;

    ctl = &D_801806C0_sndCtl;
    p = (u16 *)0x1F801C00;
    sp10 = D_80101134_spuSilentBlock;
    for (i = 0; i < 0x100; i++) {
        p[i] = 0;
    }

    D_8017EBB4_spuRegs = (SpuRegs *)0x1F801C00;
    D_8017EB80_spuDmaMadr = (void *)0x1F8010C0;
    D_8017EB84_spuDmaBcr = (void *)0x1F8010C4;
    D_8017EB88_spuDmaChcr = (void *)0x1F8010C8;
    D_8017EB8C_dmaDpcr = (volatile u32 *)0x1F8010F0;
    D_8017EB90_spuDelayReg = (void *)0x1F801014;
    D_8017EBB4_spuRegs->unk1AC = 4;

    func_80129058();
    Snd_SetDmaCallback_80131E9C((void *)((u8 *)Snd_SetDmaCallback_80131E9C + 0x24));
    tmp = func_80134E04(0xF0000009, 0x20, 0x2000, 0);
    ctl->spuEvent = tmp;
    func_80134E24(tmp);
    func_80129068();

    *D_8017EB8C_dmaDpcr |= 0xB0000;
    ctl->seVoiceMax = 8;
    ctl->voices = 0;
    ctl->seVoices = 0;
    ctl->rate = 0x3C;
    D_8017EBB4_spuRegs->unk1AA = 0xC000;
    Snd_SpinDelay_8012EFB0(2);

    Snd_QueueSpuWrite_80133004(&sp10, 0x1010, 0x10);
    while (Snd_GetDmaBusy_801331F8() != 0) {
        ;
    }

    for (i = 0; i < 0x18; i++) {
        D_8017EBB4_spuRegs->voice[i].unk0 = 0;
        D_8017EBB4_spuRegs->voice[i].unk2 = 0;
        D_8017EBB4_spuRegs->voice[i].unk4 = 0x1000;
        D_8017EBB4_spuRegs->voice[i].unk6 = 0x1010;
        D_8017EBB4_spuRegs->voice[i].unk8 = 0;
        D_8017EBB4_spuRegs->voice[i].unkA = 0;
    }

    D_8017EBB4_spuRegs->unk188 = 0xFFFF;
    D_8017EBB4_spuRegs->unk18A = 0xFF;
    Snd_SpinDelay_8012EFB0(4);
    D_8017EBB4_spuRegs->unk18C = 0xFFFF;
    D_8017EBB4_spuRegs->unk18E = 0xFF;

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
