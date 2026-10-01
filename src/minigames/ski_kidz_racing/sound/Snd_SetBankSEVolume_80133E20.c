#include "ctx.h"
#include "sound.h"

extern SndBank D_8017E4C0_sndBanks[];
extern SndBankHdr *D_8017EBB0_sndBankHeader;
extern u8 *D_80180708_sndCurData;
extern SndChannel *D_8018070C_sndChannel;
extern SndVoice D_8017DB30_sndVoices[];
extern SndCtl D_801806C0_sndCtl;
extern SpuRegs *D_8017EBB4_spuRegs;
extern void Snd_UpdateVoiceVolume_801320C0(u16);
extern void Snd_SetMasterVolume_80133BB8(s32, s32);
extern u16 D_801806F2_sndMono;
extern s16 Snd_MonoMix_80132920(s16, s16);

s16 Snd_SetBankSEVolume_80133E20(s16 id, s16 vol) {
    SndBank *e;
    SndBank *base;
    SndBankHdr *h;
    s32 off;
    u8 i;
    u16 t;
    s16 ret;

    base = D_8017E4C0_sndBanks;
    e = &base[id];
    h = e->hdr;
    D_8017EBB0_sndBankHeader = h;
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
    D_80180708_sndCurData = (u8 *)e->hdr + off;
    ret = *D_80180708_sndCurData;
    *D_80180708_sndCurData = vol;
    D_8018070C_sndChannel = (SndChannel *)((u8 *)e->hdr + D_8017EBB0_sndBankHeader->seProgOff + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_8018070C_sndChannel->outVol = (D_8018070C_sndChannel->volume * vol) >> 7;
        D_8018070C_sndChannel++;
    }
    for (i = 0; i < 0x18; i++) {
        t = D_8017DB30_sndVoices[i].active;
        if (t == 1 && D_8017DB30_sndVoices[i].isSE == t && D_8017DB30_sndVoices[i].bank == id) {
            Snd_UpdateVoiceVolume_801320C0(i);
        }
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80133FC4(s16 a, s16 b) {
    SndCtl *ctrl = &D_801806C0_sndCtl;
    s16 ret;

    if (a >= 0x100) {
        goto fail;
    }
    ret = -1;
    if (b < 0x80 && ctrl->fadeOut == 0) {
        Snd_SetMasterVolume_80133BB8(0, 0);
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

s16 func_80134064(s16 a) {
    SndCtl *ctrl = &D_801806C0_sndCtl;
    s16 ret;

    ret = -1;
    if (a < 0x100 && ctrl->fadeIn == 0) {
        ctrl->fadeOut = 1;
        ctrl->fadeLen = a;
        ctrl->fadeOutL = D_8017EBB4_spuRegs->curVolL >> 8;
        ctrl->fadeOutR = D_8017EBB4_spuRegs->curVolR >> 8;
        ret = 0;
    }
    return ret;
}

void func_801340D0(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->ctrl |= 1;
        } else {
            D_8017EBB4_spuRegs->ctrl |= 2;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->ctrl &= ~1;
        } else {
            D_8017EBB4_spuRegs->ctrl &= ~2;
        }
    }
}

void func_8013415C(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->ctrl |= 4;
        } else {
            D_8017EBB4_spuRegs->ctrl |= 8;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->ctrl &= ~4;
        } else {
            D_8017EBB4_spuRegs->ctrl &= ~8;
        }
    }
}

void func_801341E8(s16 left, s16 right) {
    s16 l;
    s16 r;

    l = left << 8;
    r = right << 8;
    if (D_801806F2_sndMono != 0) {
        r = Snd_MonoMix_80132920((s8) left << 8, (s8) right << 8);
        l = r;
    }
    D_8017EBB4_spuRegs->cdVolL = l;
    D_8017EBB4_spuRegs->cdVolR = r;
}

void func_80134244(s16 left, s16 right) {
    s16 l;
    s16 r;

    l = left << 8;
    r = right << 8;
    if (D_801806F2_sndMono != 0) {
        r = Snd_MonoMix_80132920((s8) left << 8, (s8) right << 8);
        l = r;
    }
    D_8017EBB4_spuRegs->extVolL = l;
    D_8017EBB4_spuRegs->extVolR = r;
}
