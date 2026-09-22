#include "ctx.h"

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

typedef struct StructE {
    u16 unk00;
    u8 pad02[0x1A - 0x02];
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x66 - 0x24];
} StructE;

typedef struct SndCtrl {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
    s16 unk28;
    s16 unk2A;
    u16 unk2C;
    u16 unk2E;
} SndCtrl;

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

extern E1240 D_8017E4C0[];
extern Hdr *D_8017EBB0;
extern u8 *D_80180708;
extern Prog *D_8018070C;
extern StructE D_8017DB30[];
extern SndCtrl D_801806C0;
extern SpuRegs *D_8017EBB4;
extern void func_801320C0(u16);
extern void func_80133BB8(s32, s32);
extern u16 D_801806F2;
extern s16 func_80132920(s16, s16);

s16 func_80133E20(s16 id, s16 vol) {
    E1240 *e;
    E1240 *base;
    Hdr *h;
    s32 off;
    u8 i;
    u16 t;
    s16 ret;

    base = D_8017E4C0;
    e = &base[id];
    h = (Hdr *)e->unk4;
    D_8017EBB0 = h;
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
    D_8018070C = (Prog *)(e->unk4 + D_8017EBB0->unk20 + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_8018070C->unkE = (D_8018070C->unk3 * vol) >> 7;
        D_8018070C++;
    }
    for (i = 0; i < 0x18; i++) {
        t = D_8017DB30[i].unk00;
        if (t == 1 && D_8017DB30[i].unk1A == t && D_8017DB30[i].unk22 == id) {
            func_801320C0(i);
        }
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80133FC4(s16 a, s16 b) {
    SndCtrl *ctrl = &D_801806C0;
    s16 ret;

    if (a >= 0x100) {
        goto fail;
    }
    ret = -1;
    if (b < 0x80 && ctrl->unk27 == 0) {
        func_80133BB8(0, 0);
        ret = 0;
        ctrl->unk26 = 1;
        ctrl->unk28 = a;
        ctrl->unk2A = b;
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80134064(s16 a) {
    SndCtrl *ctrl = &D_801806C0;
    s16 ret;

    ret = -1;
    if (a < 0x100 && ctrl->unk26 == 0) {
        ctrl->unk27 = 1;
        ctrl->unk28 = a;
        ctrl->unk2C = D_8017EBB4->unk1B8 >> 8;
        ctrl->unk2E = D_8017EBB4->unk1BA >> 8;
        ret = 0;
    }
    return ret;
}

void func_801340D0(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4->unk1AA |= 1;
        } else {
            D_8017EBB4->unk1AA |= 2;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4->unk1AA &= ~1;
        } else {
            D_8017EBB4->unk1AA &= ~2;
        }
    }
}

void func_8013415C(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_8017EBB4->unk1AA |= 4;
        } else {
            D_8017EBB4->unk1AA |= 8;
        }
    } else {
        if (arg1 != 0) {
            D_8017EBB4->unk1AA &= ~4;
        } else {
            D_8017EBB4->unk1AA &= ~8;
        }
    }
}

void func_801341E8(s16 arg0, s16 arg1) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = arg0 << 8;
    var_v1 = arg1 << 8;
    if (D_801806F2 != 0) {
        var_v1 = func_80132920((s8) arg0 << 8, (s8) arg1 << 8);
        var_a2 = var_v1;
    }
    D_8017EBB4->unk1B0 = var_a2;
    D_8017EBB4->unk1B2 = var_v1;
}

void func_80134244(s16 arg0, s16 arg1) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = arg0 << 8;
    var_v1 = arg1 << 8;
    if (D_801806F2 != 0) {
        var_v1 = func_80132920((s8) arg0 << 8, (s8) arg1 << 8);
        var_a2 = var_v1;
    }
    D_8017EBB4->unk1B4 = var_a2;
    D_8017EBB4->unk1B6 = var_v1;
}
