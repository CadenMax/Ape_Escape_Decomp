#include "ctx.h"
#include "sound.h"

extern SndBank D_8016ED00_sndBanks[];
extern SndBankHdr *D_8016F3F0_sndBankHeader;
extern u8 *D_80170F48_sndCurData;
extern SndChannel *D_80170F4C_sndChannel;
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern SpuRegs *D_8016F3F4_spuRegs;
extern u16 D_80170F32_sndMono;
extern void Snd_UpdateVoiceVolume_801265A0(u8);
extern void Snd_SetMasterVolume_80128098(s32, s32);
extern s16 Snd_MaxVolume_80126E00(s16, s16);

s16 Snd_SetBankSEVolume_80128300(s16 id, s16 vol) {
    SndBank *e;
    SndBank *base;
    SndBankHdr *h;
    s32 off;
    u8 i;
    u16 t;
    s16 ret;

    base = D_8016ED00_sndBanks;
    e = &base[id];
    h = e->hdr;
    D_8016F3F0_sndBankHeader = h;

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

    D_80170F48_sndCurData = (u8 *)e->hdr + off;
    ret = *D_80170F48_sndCurData;
    *D_80170F48_sndCurData = vol;
    D_80170F4C_sndChannel = (SndChannel *)((u8 *)e->hdr + D_8016F3F0_sndBankHeader->seProgOff + 0x10);

    for (i = 0; i < 0x18; i++) {
        D_80170F4C_sndChannel->outVol = (D_80170F4C_sndChannel->volume * vol) >> 7;
        D_80170F4C_sndChannel++;
    }

    for (i = 0; i < 0x18; i++) {
        t = D_8016E370_sndVoices[i].active;
        if (t == 1 && D_8016E370_sndVoices[i].isSE == t && D_8016E370_sndVoices[i].bank == id) {
            Snd_UpdateVoiceVolume_801265A0(i);
        }
    }

    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_801284A4(s16 len, s16 vol) {
    SndCtl *ctrl = &D_80170F00_sndCtl;
    s16 ret;

    if (len >= 0x100) {
        goto fail;
    }

    ret = -1;

    if (vol < 0x80 && ctrl->fadeOut == 0) {
        Snd_SetMasterVolume_80128098(0, 0);
        ret = 0;
        ctrl->fadeIn = 1;
        ctrl->fadeLen = len;
        ctrl->fadeInVol = vol;
    }

    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80128544(s16 len) {
    SndCtl *ctrl = &D_80170F00_sndCtl;
    s16 ret;

    ret = -1;

    if (len < 0x100 && ctrl->fadeIn == 0) {
        ctrl->fadeOut = 1;
        ctrl->fadeLen = len;
        ctrl->fadeOutL = D_8016F3F4_spuRegs->curVolL >> 8;
        ctrl->fadeOutR = D_8016F3F4_spuRegs->curVolR >> 8;
        ret = 0;
    }

    return ret;
}

void func_801285B0(s16 on, s16 cd) {
    if (on != 0) {
        if (cd != 0) {
            D_8016F3F4_spuRegs->ctrl |= 1;
        } else {
            D_8016F3F4_spuRegs->ctrl |= 2;
        }
    } else {
        if (cd != 0) {
            D_8016F3F4_spuRegs->ctrl &= ~1;
        } else {
            D_8016F3F4_spuRegs->ctrl &= ~2;
        }
    }
}

void func_8012863C(s16 on, s16 cd) {
    if (on != 0) {
        if (cd != 0) {
            D_8016F3F4_spuRegs->ctrl |= 4;
        } else {
            D_8016F3F4_spuRegs->ctrl |= 8;
        }
    } else {
        if (cd != 0) {
            D_8016F3F4_spuRegs->ctrl &= ~4;
        } else {
            D_8016F3F4_spuRegs->ctrl &= ~8;
        }
    }
}

void func_801286C8(s16 l, s16 r) {
    s16 volL;
    s16 volR;

    volL = l << 8;
    volR = r << 8;

    if (D_80170F32_sndMono != 0) {
        volR = Snd_MaxVolume_80126E00((s8) l << 8, (s8) r << 8);
        volL = volR;
    }

    D_8016F3F4_spuRegs->cdVolL = volL;
    D_8016F3F4_spuRegs->cdVolR = volR;
}

void func_80128724(s16 l, s16 r) {
    s16 volL;
    s16 volR;

    volL = l << 8;
    volR = r << 8;

    if (D_80170F32_sndMono != 0) {
        volR = Snd_MaxVolume_80126E00((s8) l << 8, (s8) r << 8);
        volL = volR;
    }

    D_8016F3F4_spuRegs->extVolL = volL;
    D_8016F3F4_spuRegs->extVolR = volR;
}
