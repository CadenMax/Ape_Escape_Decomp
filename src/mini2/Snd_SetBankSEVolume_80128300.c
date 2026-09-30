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
    u8 pad0[0x1AA];
    u16 unk1AA;
    u8 pad1AC[4];
    s16 unk1B0;
    s16 unk1B2;
    s16 unk1B4;
    s16 unk1B6;
    u16 unk1B8;
    u16 unk1BA;
} SpuRegs;

extern E1240 D_8016ED00_sndBanks[];
extern Hdr *D_8016F3F0_sndBankHeader;
extern u8 *D_80170F48;
extern Prog *D_80170F4C_sndChannel;
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern SpuRegs *D_8016F3F4_spuRegs;
extern u16 D_80170F32_sndMono;
extern void Snd_UpdateVoiceVolume_801265A0(u8);
extern void Snd_SetMasterVolume_80128098(s32, s32);
extern s16 Snd_MonoMix_80126E00(s16, s16);

s16 Snd_SetBankSEVolume_80128300(s16 id, s16 vol) {
    E1240 *e;
    E1240 *base;
    Hdr *h;
    s32 off;
    u8 i;
    u16 t;
    s16 ret;

    base = D_8016ED00_sndBanks;
    e = &base[id];
    h = (Hdr *)e->unk4;
    D_8016F3F0_sndBankHeader = h;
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
    D_80170F48 = e->unk4 + off;
    ret = *D_80170F48;
    *D_80170F48 = vol;
    D_80170F4C_sndChannel = (Prog *)(e->unk4 + D_8016F3F0_sndBankHeader->unk20 + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_80170F4C_sndChannel->unkE = (D_80170F4C_sndChannel->unk3 * vol) >> 7;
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
        ctrl->fadeOutL = D_8016F3F4_spuRegs->unk1B8 >> 8;
        ctrl->fadeOutR = D_8016F3F4_spuRegs->unk1BA >> 8;
        ret = 0;
    }
    return ret;
}

void func_801285B0(s16 on, s16 arg1) {
    if (on != 0) {
        if (arg1 != 0) {
            D_8016F3F4_spuRegs->unk1AA |= 1;
        } else {
            D_8016F3F4_spuRegs->unk1AA |= 2;
        }
    } else {
        if (arg1 != 0) {
            D_8016F3F4_spuRegs->unk1AA &= ~1;
        } else {
            D_8016F3F4_spuRegs->unk1AA &= ~2;
        }
    }
}

void func_8012863C(s16 on, s16 arg1) {
    if (on != 0) {
        if (arg1 != 0) {
            D_8016F3F4_spuRegs->unk1AA |= 4;
        } else {
            D_8016F3F4_spuRegs->unk1AA |= 8;
        }
    } else {
        if (arg1 != 0) {
            D_8016F3F4_spuRegs->unk1AA &= ~4;
        } else {
            D_8016F3F4_spuRegs->unk1AA &= ~8;
        }
    }
}

void func_801286C8(s16 l, s16 r) {
    s16 volL;
    s16 volR;

    volL = l << 8;
    volR = r << 8;
    if (D_80170F32_sndMono != 0) {
        volR = Snd_MonoMix_80126E00((s8) l << 8, (s8) r << 8);
        volL = volR;
    }
    D_8016F3F4_spuRegs->unk1B0 = volL;
    D_8016F3F4_spuRegs->unk1B2 = volR;
}

void func_80128724(s16 l, s16 r) {
    s16 volL;
    s16 volR;

    volL = l << 8;
    volR = r << 8;
    if (D_80170F32_sndMono != 0) {
        volR = Snd_MonoMix_80126E00((s8) l << 8, (s8) r << 8);
        volL = volR;
    }
    D_8016F3F4_spuRegs->unk1B4 = volL;
    D_8016F3F4_spuRegs->unk1B6 = volR;
}
