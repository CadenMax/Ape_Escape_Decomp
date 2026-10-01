#include "ctx.h"
#include "sound.h"

extern SndBank D_800E1240_sndBanks[];
extern SndBankHdr *D_800E1930_sndBankHeader;
extern u8 *D_800B4EA4_sndCurData;
extern SndChannel *D_800B4EA0_sndChannel;
extern SndVoice D_800E08B0_sndVoices[];
extern SndCtl D_800F7680_sndCtl;
extern SpuRegs *D_800E1934_spuRegs;
extern void Snd_UpdateVoiceVolume_800A09E0(u16);
extern void Snd_SetMasterVolume_800A24C0(s32, s32);

s16 Snd_SetBankSEVolume_800A2720(s16 id, s16 vol) {
    SndBank *e;
    SndBank *base;
    SndBankHdr *h;
    s32 off;
    u16 i;
    u16 t;
    s16 ret;

    base = D_800E1240_sndBanks;
    e = &base[id];
    h = e->hdr;
    D_800E1930_sndBankHeader = h;
    if (e->used != 1) {
        goto fail;
    }
    off = h->seProgOff;
    if (off == -1) {
        goto fail;
    }
    if (id & 0xFF80) {
        goto fail;
    }
    if (vol >= 0x80) {
        goto fail;
    }
    D_800B4EA4_sndCurData = (u8 *)e->hdr + off;
    ret = *D_800B4EA4_sndCurData;
    *D_800B4EA4_sndCurData = vol;
    D_800B4EA0_sndChannel = (SndChannel *)((u8 *)e->hdr + D_800E1930_sndBankHeader->seProgOff + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_800B4EA0_sndChannel->outVol = (D_800B4EA0_sndChannel->volume * vol) >> 7;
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
        ctrl->fadeOutL = D_800E1934_spuRegs->curVolL >> 8;
        ctrl->fadeOutR = D_800E1934_spuRegs->curVolR >> 8;
        ret = 0;
    }
    return ret;
}
