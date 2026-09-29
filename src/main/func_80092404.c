#include "ctx.h"

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
    u8 padA[0x10 - 0xA];
    s16 unk10;
    u8 pad12[0x16 - 0x12];
    s16 unk16;
} Arg;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x14 - 0xC];
    s16 unk14;
    u8 pad16[0x24 - 0x16];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[0x32 - 0x2A];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Thing;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x34 - 0x30];
    s32 unk34;
    u8 pad38[0x44 - 0x38];
    s16 unk44;
} Cam;

extern Cam D_800EC2A0_player;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_80043420(s32, s32, s32);

s32 func_80092404(Arg *a, Thing *t) {
    s32 hit;
    s32 h;
    s32 w;
    s32 ret;
    s32 v;
    Cam *c;
    Cam *c2;
    s16 r;
    s32 unused[2];

    hit = 0;
    if ((u16)(a->unk8 - 4) < 4) {
        if ((u16)(a->unk8 - 6) < 2) {
            do {
            h = t->unk36 * (func_8002FC40(a->unk16) << 1) / 4096;
            } while (0);
            v = func_8002FB70(a->unk16);
            w = t->unk36 * (v << 1) / 8192;
        } else {
            h = t->unk36 * (func_8002FB70(a->unk16) << 1) / 4096;
            v = func_8002FC40(a->unk16);
            w = t->unk36 * (v << 1) / 8192;
        }
        if (t->unk34 - 0x20 < h || w < 0x40) {
                        w = a->unk10;
            ret = 0;
            if (t->unk2 - 0x10 >= D_800EC2A0_player.unk28 && D_800EC2A0_player.unk28 >= t->unk2 - h + 0x20) {
                if ((D_800EC2A0_player.unk24 - t->unk0 >= 0 ? D_800EC2A0_player.unk24 - t->unk0 : t->unk0 - D_800EC2A0_player.unk24) < t->unk6) {
                    if ((D_800EC2A0_player.unk2C - t->unk4 >= 0 ? D_800EC2A0_player.unk2C - t->unk4 : t->unk4 - D_800EC2A0_player.unk2C) < t->unkA + D_800EC2A0_player.unk44) {
                        hit = 1;
                    }
                }
            }
            h = t->unk34;
        } else {
            ret = 0;
            if (h < 0x40) {
                h = a->unk10 * 2;
                w = t->unk36;
            } else {
                ret = 0x2000;
            }
        }
        t->unkA = w;
        t->unk8 = h;
    } else if ((u16)a->unk8 < 4) {
        if ((u16)(a->unk8 - 2) < 2) {
            h = t->unk32 * (func_8002FC40(a->unk16) << 1) / 4096;
            v = func_8002FB70(a->unk16);
            w = t->unk32 * (v << 1) / 8192;
        } else {
            h = t->unk32 * (func_8002FB70(a->unk16) << 1) / 4096;
            v = func_8002FC40(a->unk16);
            w = t->unk32 * (v << 1) / 8192;
        }
        if (t->unk34 - 0x20 < h || w < 0x40) {
                        w = a->unk10;
            ret = 0;
            if (t->unk2 - 0x10 >= D_800EC2A0_player.unk28 && D_800EC2A0_player.unk28 >= t->unk2 - h + 0x20) {
                if ((D_800EC2A0_player.unk2C - t->unk4 >= 0 ? D_800EC2A0_player.unk2C - t->unk4 : t->unk4 - D_800EC2A0_player.unk2C) < t->unkA) {
                    if ((D_800EC2A0_player.unk24 - t->unk0 >= 0 ? D_800EC2A0_player.unk24 - t->unk0 : t->unk0 - D_800EC2A0_player.unk24) < t->unk6 + D_800EC2A0_player.unk44) {
                        hit = 1;
                    }
                }
            }
            h = t->unk34;
        } else {
            ret = 0;
            if (h < 0x40) {
                h = a->unk10 * 2;
                w = t->unk32;
            } else {
                ret = 0x2000;
            }
        }
        t->unk6 = w;
        t->unk8 = h;
    }
    if (a->unk16 < 0x200 && hit == 0 && ret == 0x2000) {
        t->unk14 = 0xE;
    } else {
        t->unk14 = 6;
    }
    t->unk2 = t->unk26;
    switch ((s16)a->unk8) {
    case 6:
        t->unk4 = r = t->unk28 - (t->unk36 - w);
        if (ret == 0x2000) {
            ret = 0x2055;
            t->unk2 -= a->unk10 * 2;
            break;
        }
        if (hit) {
            { s32 k = t->unkA; k += D_800EC2A0_player.unk44; D_800EC2A0_player.unk2C = r - k; }
        }
        break;
    case 5:
        t->unk4 = t->unk28 - (t->unk36 - w);
        t->unk2 -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2057;
        }
        break;
    case 7:
        t->unk4 = r = t->unk28 + (t->unk36 - w);
        if (ret == 0x2000) {
            ret = 0x2057;
            t->unk2 -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.unk2C = t->unkA + D_800EC2A0_player.unk44 + r;
        }
        break;
    case 4:
        t->unk4 = t->unk28 + (t->unk36 - w);
        t->unk2 -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2055;
        }
        break;
    case 3:
        t->unk0 = r = t->unk24 - (t->unk32 - w);
        if (ret == 0x2000) {
            ret = 0x2058;
            t->unk2 -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.unk24 -= (t->unk6 + D_800EC2A0_player.unk44) - (D_800EC2A0_player.unk24 - r);
        }
        break;
    case 0:
        t->unk0 = t->unk24 + (t->unk32 - w);
        t->unk2 -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2058;
        }
        break;
    case 2:
        t->unk0 = r = t->unk24 + (t->unk32 - w);
        if (ret == 0x2000) {
            ret = 0x2056;
            t->unk2 -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.unk24 += (t->unk6 + D_800EC2A0_player.unk44) - (r - D_800EC2A0_player.unk24);
        }
        break;
    case 1:
        t->unk0 = t->unk24 - (t->unk32 - w);
        t->unk2 -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2056;
        }
        break;
    }
    if ((D_800EC2A0_player.unk24 - t->unk0 >= 0 ? D_800EC2A0_player.unk24 - t->unk0 : t->unk0 - D_800EC2A0_player.unk24) < t->unk6 &&
        (D_800EC2A0_player.unk2C - t->unk4 >= 0 ? D_800EC2A0_player.unk2C - t->unk4 : t->unk4 - D_800EC2A0_player.unk2C) < t->unkA) {
        c2 = &D_800EC2A0_player;
        v = func_80043420(c2->unk24, c2->unk28 + c2->unk34, c2->unk2C);
        if (v < c2->unk28 + c2->unk34) {
            c2->unk28 = v;
        }
    }
    return ret;
}
