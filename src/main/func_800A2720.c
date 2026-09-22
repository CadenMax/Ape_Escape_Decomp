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
    u8 pad0[0x1B8];
    u16 unk1B8;
    u16 unk1BA;
} SpuRegs;

extern E1240 D_800E1240[];
extern Hdr *D_800E1930;
extern u8 *D_800B4EA4;
extern Prog *D_800B4EA0;
extern StructE D_800E08B0[];
extern SndCtrl D_800F7680;
extern SpuRegs *D_800E1934;
extern void func_800A09E0(u16);
extern void func_800A24C0(s32, s32);

s16 func_800A2720(s16 id, s16 vol) {
    E1240 *e;
    E1240 *base;
    Hdr *h;
    s32 off;
    u16 i;
    u16 t;
    s16 ret;

    base = D_800E1240;
    e = &base[id];
    h = (Hdr *)e->unk4;
    D_800E1930 = h;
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
    D_800B4EA0 = (Prog *)(e->unk4 + D_800E1930->unk20 + 0x10);
    for (i = 0; i < 0x18; i++) {
        D_800B4EA0->unkE = (D_800B4EA0->unk3 * vol) >> 7;
        D_800B4EA0++;
    }
    for (i = 0; i < 0x18; i++) {
        t = D_800E08B0[i].unk00;
        if (t == 1 && D_800E08B0[i].unk1A == t && D_800E08B0[i].unk22 == id) {
            func_800A09E0(i);
        }
    }
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A28D0(s16 a, s16 b) {
    SndCtrl *ctrl = &D_800F7680;
    s16 ret;

    if (a >= 0x100) {
        goto fail;
    }
    ret = -1;
    if (b < 0x80 && ctrl->unk27 == 0) {
        func_800A24C0(0, 0);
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

s16 func_800A2970(s16 a) {
    SndCtrl *ctrl = &D_800F7680;
    s16 ret;

    ret = -1;
    if (a < 0x100 && ctrl->unk26 == 0) {
        ctrl->unk27 = 1;
        ctrl->unk28 = a;
        ctrl->unk2C = D_800E1934->unk1B8 >> 8;
        ctrl->unk2E = D_800E1934->unk1BA >> 8;
        ret = 0;
    }
    return ret;
}
