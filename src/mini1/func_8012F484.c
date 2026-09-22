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

extern Unk08B0 D_8017DB30[24];
extern Unk7680 D_801806C0;

u8 func_8012F484(u8 arg0, u8 arg1) {
    Unk7680 *g;
    u8 i;
    u8 j;
    u8 min;
    u8 found;
    u16 x;
    u16 y;
    u16 w;
    u8 idx;

    found = 0;
    g = &D_801806C0;
    min = 0x18;
    if (arg0 != 0) {
        for (i = 0; i < 0x18; i++) {
            if (D_8017DB30[i].unk1A == 1 && D_8017DB30[i].unk20 == arg0) {
                for (j = 0; j < 0x18; j++) {
                    if (D_8017DB30[i].unkA < D_8017DB30[j].unkA && D_8017DB30[i].unkA != 0x40) {
                        D_8017DB30[j].unkA = D_8017DB30[j].unkA - 1;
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
                if (D_8017DB30[i].unk1A == 1) {
                    if (D_8017DB30[i].unkA >= j && D_8017DB30[i].unkA < min) {
                        min = D_8017DB30[i].unkA;
                        found = i;
                    }
                }
            }
            if (D_8017DB30[found].unk1E <= arg1) {
                for (j = 0; j < 0x18; j++) {
                    w = D_8017DB30[j].unkA;
                    if (min < w && w != 0xFFFF) {
                        D_8017DB30[j].unkA = w - 1;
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
        if (D_8017DB30[g->unkF].unk0 == 0) {
            arg0 = *(volatile u8 *)&g->unkF;
            g->unkD++;
            goto end;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30[i].unk8 == 1 && D_8017DB30[i].unk1A != 1) {
            for (j = i; j < 0x18; j++) {
                if (D_8017DB30[j].unk8 == 1 && D_8017DB30[j].unk1A != 1 && D_8017DB30[j].unkA < min) {
                    min = D_8017DB30[j].unkA;
                    arg0 = j;
                }
            }
            goto shift;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30[i].unk1A != 1 && D_8017DB30[i].unkA < min) {
            min = D_8017DB30[i].unkA;
            arg0 = i;
        }
    }
shift:
    for (j = 0; j < 0x18; j++) {
        y = D_8017DB30[j].unkA;
        if (min < y && y != 0xFFFF) {
            D_8017DB30[j].unkA = y - 1;
        }
    }
    g->unkD++;
    g->unk0--;
end:
    return arg0;
}
