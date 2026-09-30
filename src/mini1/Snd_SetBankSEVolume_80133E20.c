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

extern E1240 D_8017E4C0_sndBanks[];
extern Hdr *D_8017EBB0_sndBankHeader;
extern u8 *D_80180708;
extern Prog *D_8018070C_sndChannel;
extern SndVoice D_8017DB30_sndVoices[];
extern SndCtl D_801806C0_sndCtl;
extern SpuRegs *D_8017EBB4_spuRegs;
extern void Snd_UpdateVoiceVolume_801320C0(u16);
extern void Snd_SetMasterVolume_80133BB8(s32, s32);
extern u16 D_801806F2_sndMono;
extern s16 Snd_MonoMix_80132920(s16, s16);

s16 Snd_SetBankSEVolume_80133E20(s16 id, s16 vol) {
    E1240 *e;
    E1240 *base;
    Hdr *h;
    s32 off;
    u8 i;
    u16 t;
    s16 ret;

    base = D_8017E4C0_sndBanks;
    e = &base[id];
    h = (Hdr *)e->unk4;
    D_8017EBB0_sndBankHeader = h;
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
    D_80180708 = e->unk4 + off;
    ret = *D_80180708;
    *D_80180708 = vol;
    D_8018070C_sndChannel = (Prog *)(e->unk4 + D_8017EBB0_sndBankHeader->unk20 + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_8018070C_sndChannel->unkE = (D_8018070C_sndChannel->unk3 * vol) >> 7;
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
        ctrl->fadeOutL = D_8017EBB4_spuRegs->unk1B8 >> 8;
        ctrl->fadeOutR = D_8017EBB4_spuRegs->unk1BA >> 8;
        ret = 0;
    }
    return ret;
}

void func_801340D0(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->unk1AA |= 1;
        } else {
            D_8017EBB4_spuRegs->unk1AA |= 2;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->unk1AA &= ~1;
        } else {
            D_8017EBB4_spuRegs->unk1AA &= ~2;
        }
    }
}

void func_8013415C(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->unk1AA |= 4;
        } else {
            D_8017EBB4_spuRegs->unk1AA |= 8;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4_spuRegs->unk1AA &= ~4;
        } else {
            D_8017EBB4_spuRegs->unk1AA &= ~8;
        }
    }
}

void func_801341E8(s16 arg0, s16 arg1) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = arg0 << 8;
    var_v1 = arg1 << 8;
    if (D_801806F2_sndMono != 0) {
        var_v1 = Snd_MonoMix_80132920((s8) arg0 << 8, (s8) arg1 << 8);
        var_a2 = var_v1;
    }
    D_8017EBB4_spuRegs->unk1B0 = var_a2;
    D_8017EBB4_spuRegs->unk1B2 = var_v1;
}

void func_80134244(s16 arg0, s16 arg1) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = arg0 << 8;
    var_v1 = arg1 << 8;
    if (D_801806F2_sndMono != 0) {
        var_v1 = Snd_MonoMix_80132920((s8) arg0 << 8, (s8) arg1 << 8);
        var_a2 = var_v1;
    }
    D_8017EBB4_spuRegs->unk1B4 = var_a2;
    D_8017EBB4_spuRegs->unk1B6 = var_v1;
}
