#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x20];
    s32 unk20;
} Hdr;

typedef struct E1240 {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
} E1240;

typedef struct Prog {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    u8 unkE;
    u8 padF;
} Prog;

typedef struct SpuRegs {
    u8 pad0[0x1B8];
    u16 unk1B8;
    u16 unk1BA;
} SpuRegs;

extern E1240 D_800E1240_sndBanks[];
extern Hdr *D_800E1930_sndBankHeader;
extern u8 *D_800B4EA4;
extern Prog *D_800B4EA0_sndChannel;
extern SndVoice D_800E08B0_sndVoices[];
extern SndCtl D_800F7680_sndCtl;
extern SpuRegs *D_800E1934_spuRegs;
extern void Snd_UpdateVoiceVolume_800A09E0(u16);
extern void Snd_SetMasterVolume_800A24C0(s32, s32);

s16 Snd_SetBankSEVolume_800A2720(s16 id, s16 vol) {
    E1240 *e;
    E1240 *base;
    Hdr *h;
    s32 off;
    u16 i;
    u16 t;
    s16 ret;

    base = D_800E1240_sndBanks;
    e = &base[id];
    h = (Hdr *)e->unk4;
    D_800E1930_sndBankHeader = h;
    if (e->unk0 != 1) {
        goto fail;
    }
    off = h->unk20;
    if (off == -1) {
        goto fail;
    }
    if (id & 0xFF80) {
        goto fail;
    }
    if (vol >= 0x80) {
        goto fail;
    }
    D_800B4EA4 = e->unk4 + off;
    ret = *D_800B4EA4;
    *D_800B4EA4 = vol;
    D_800B4EA0_sndChannel = (Prog *)(e->unk4 + D_800E1930_sndBankHeader->unk20 + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_800B4EA0_sndChannel->unkE = (D_800B4EA0_sndChannel->unk3 * vol) >> 7;
        D_800B4EA0_sndChannel++;
    }
    for (i = 0; i < 0x18; i++) {
        t = D_800E08B0_sndVoices[i].active;
        if (t == 1 && D_800E08B0_sndVoices[i].isSE == t && D_800E08B0_sndVoices[i].bank == id) {
            Snd_UpdateVoiceVolume_800A09E0(i);
        }
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A28D0(s16 a, s16 b) {
    SndCtl *ctrl = &D_800F7680_sndCtl;
    s16 ret;

    if (a >= 0x100) {
        goto fail;
    }
    ret = -1;
    if (b < 0x80 && ctrl->fadeOut == 0) {
        Snd_SetMasterVolume_800A24C0(0, 0);
        ret = 0;
        ctrl->fadeIn = 1;
        ctrl->fadeLen = a;
        ctrl->fadeInVol = b;
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A2970(s16 a) {
    SndCtl *ctrl = &D_800F7680_sndCtl;
    s16 ret;

    ret = -1;
    if (a < 0x100 && ctrl->fadeIn == 0) {
        ctrl->fadeOut = 1;
        ctrl->fadeLen = a;
        ctrl->fadeOutL = D_800E1934_spuRegs->unk1B8 >> 8;
        ctrl->fadeOutR = D_800E1934_spuRegs->unk1BA >> 8;
        ret = 0;
    }
    return ret;
}
