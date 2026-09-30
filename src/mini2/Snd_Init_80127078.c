#include "ctx.h"
#include "sound.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} SpuVoiceRegs;

typedef struct {
    SpuVoiceRegs voice[24];
    u16 unk180[4];
    u16 unk188;
    u16 unk18A;
    u16 unk18C;
    u16 unk18E;
    u16 unk190[0xD];
    u16 unk1AA;
    u16 unk1AC;
} SpuRegs;

typedef struct {
    u8 b[0x10];
} Buf16;

typedef struct {
    s16 unk0[0x32];
    s16 unk64;
} Chan;

extern Buf16 D_80100C54_spuSilentBlock;
extern SpuRegs *D_8016F3F4_spuRegs;
extern volatile u32 *D_8016F3C0_spuDmaMadr;
extern volatile u32 *D_8016F3C4_spuDmaBcr;
extern volatile u32 *D_8016F3C8_spuDmaChcr;
extern volatile u32 *D_8016F3CC_dmaDpcr;
extern volatile u32 *D_8016F3D0_spuDelayReg;
extern Chan D_8016E370_sndVoices[];
extern s32 D_8016ED00_sndBanks[0x7F][3];
extern SndCtl D_80170F00_sndCtl;

extern void Snd_QueueSpuWrite_801274E4(void *, s32, s32);
extern s16 Snd_GetDmaBusy_801276D8(void);
extern void Snd_SpinDelay_80123490(s32);
extern void func_8011D5A8(void);
extern void Snd_SetDmaCallback_8012637C(void *);
extern void *func_801292E4(s32, s32, s32, s32);
extern void func_80129304(void *);
extern void func_8011D5B8(void);

void Snd_Init_80127078(void) {
    SndCtl *ctrl = &D_80170F00_sndCtl;
    volatile u16 *spu = (volatile u16 *)0x1F801C00;
    Buf16 buf = D_80100C54_spuSilentBlock;
    u16 i;
    u16 j;

    for (i = 0; i < 0x100; i++) {
        spu[i] = 0;
    }

    D_8016F3F4_spuRegs = (SpuRegs *)0x1F801C00;
    D_8016F3C0_spuDmaMadr = (volatile u32 *)0x1F8010C0;
    D_8016F3C4_spuDmaBcr = (volatile u32 *)0x1F8010C4;
    D_8016F3C8_spuDmaChcr = (volatile u32 *)0x1F8010C8;
    D_8016F3CC_dmaDpcr = (volatile u32 *)0x1F8010F0;
    D_8016F3D0_spuDelayReg = (volatile u32 *)0x1F801014;
    D_8016F3F4_spuRegs->unk1AC = 4;
    func_8011D5A8();
    Snd_SetDmaCallback_8012637C((void *)((u8 *)&Snd_SetDmaCallback_8012637C + 0x24));
    ctrl->spuEvent = (s32)func_801292E4(0xF0000009, 0x20, 0x2000, 0);
    func_80129304((void *)ctrl->spuEvent);
    func_8011D5B8();
    *D_8016F3CC_dmaDpcr |= 0xB0000;
    ctrl->seVoiceMax = 8;
    ctrl->voices = 0;
    ctrl->seVoices = 0;
    ctrl->rate = 0x3C;
    D_8016F3F4_spuRegs->unk1AA = 0xC000;
    Snd_SpinDelay_80123490(2);
    Snd_QueueSpuWrite_801274E4(&buf, 0x1010, 0x10);
    while (Snd_GetDmaBusy_801276D8() != 0) {
    }

    for (i = 0; i < 0x18; i++) {
        D_8016F3F4_spuRegs->voice[i].unk0 = 0;
        D_8016F3F4_spuRegs->voice[i].unk2 = 0;
        D_8016F3F4_spuRegs->voice[i].unk4 = 0x1000;
        D_8016F3F4_spuRegs->voice[i].unk6 = 0x1010;
        D_8016F3F4_spuRegs->voice[i].unk8 = 0;
        D_8016F3F4_spuRegs->voice[i].unkA = 0;
    }

    D_8016F3F4_spuRegs->unk188 = 0xFFFF;
    D_8016F3F4_spuRegs->unk18A = 0xFF;
    Snd_SpinDelay_80123490(4);
    D_8016F3F4_spuRegs->unk18C = 0xFFFF;
    D_8016F3F4_spuRegs->unk18E = 0xFF;

    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x32; j++) {
            D_8016E370_sndVoices[i].unk0[j] = 0;
        }
    }

    for (i = 0; i < 0x7F; i++) {
        for (j = 0; j < 3; j++) {
            D_8016ED00_sndBanks[i][j] = 0;
        }
    }

    for (i = 0; i < 0x18; i++) {
        D_8016E370_sndVoices[i].unk0[0x27] = 0x78;
    }
}
