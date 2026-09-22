#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 padC[0x1A - 0xC];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 pad22[0x66 - 0x22];
} Unk08B0;

typedef struct {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[9];
    u8 unkD;
    u8 padE;
    u8 unkF;
} Unk7680;

extern Unk08B0 D_800E08B0[24];
extern Unk7680 D_800F7680;

u8 func_8009DD80(u8 arg0, u8 arg1) {
    Unk7680 *g;
    u16 i;
    u16 j;
    u16 min;
    u16 found;
    u16 x;
    u16 y;
    u16 w;
    u8 idx;

    found = 0;
    g = &D_800F7680;
    min = 0x18;
    if (arg0 != 0) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0[i].unk1A == 1 && D_800E08B0[i].unk20 == arg0) {
                for (j = 0; j < 0x18; j++) {
                    if (D_800E08B0[i].unkA < D_800E08B0[j].unkA && D_800E08B0[i].unkA != 0x40) {
                        D_800E08B0[j].unkA = D_800E08B0[j].unkA - 1;
                    }
                }
                arg0 = i;
                g->unk0--;
                goto end;
            }
        }
    }
    if (g->unkD >= g->unk3) {
        for (j = 0; j < 0x18; j++) {
            for (i = 0; i < 0x18; i++) {
                if (D_800E08B0[i].unk1A == 1) {
                    x = D_800E08B0[i].unkA;
                    if (x >= j && x < min) {
                        min = x;
                        found = i;
                    }
                }
            }
            if (arg1 >= D_800E08B0[found].unk1E) {
                for (j = 0; j < 0x18; j++) {
                    w = D_800E08B0[j].unkA;
                    if (min < w && w != 0xFFFF) {
                        D_800E08B0[j].unkA = w - 1;
                    }
                }
                arg0 = found;
                g->unk0--;
                goto end;
            }
            min = 0x18;
        }
        arg0 = 0xFF;
        goto end;
    }
    for (i = 0; i < 0x18; i++) {
        if (*(volatile u8 *)&g->unkF < 0x17) {
            idx = *(volatile u8 *)&g->unkF + 1;
        } else {
            idx = 0;
        }
        g->unkF = idx;
        if (D_800E08B0[g->unkF].unk0 == 0) {
            arg0 = *(volatile u8 *)&g->unkF;
            g->unkD++;
            goto end;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0[i].unk8 == 1 && D_800E08B0[i].unk1A != 1) {
            for (j = i; j < 0x18; j++) {
                if (D_800E08B0[j].unk8 == 1 && D_800E08B0[j].unk1A != 1 && D_800E08B0[j].unkA < min) {
                    min = D_800E08B0[j].unkA;
                    arg0 = j;
                }
            }
            goto shift;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0[i].unk1A != 1 && D_800E08B0[i].unkA < min) {
            min = D_800E08B0[i].unkA;
            arg0 = i;
        }
    }
shift:
    for (j = 0; j < 0x18; j++) {
        y = D_800E08B0[j].unkA;
        if (min < y && y != 0xFFFF) {
            D_800E08B0[j].unkA = y - 1;
        }
    }
    g->unkD++;
    g->unk0--;
end:
    return arg0;
}
