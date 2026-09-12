#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC[0x1A - 0xC];
    u16 unk1A;
    u8 unk1C[0x66 - 0x1C];
} Unk08B0;

typedef struct {
    u8 unk0;
    u8 unk1[0xF - 0x1];
    u8 unkF;
} Unk7680;

extern Unk08B0 D_8017DB30[24];
extern Unk7680 D_801806C0;

u8 func_8012F2A0(void) {
    Unk7680 *g;
    u8 i;
    u8 min;
    u16 val;
    u8 idx;

    min = 0x18;
    g = &D_801806C0;
    i = 0;
    do {
        if (*(volatile u8 *)&g->unkF < 0x17) {
            idx = *(volatile u8 *)&g->unkF + 1;
        } else {
            idx = 0;
        }
        g->unkF = idx;
        if (D_8017DB30[g->unkF].unk0 == 0) {
            goto end;
        }
        i++;
    } while (i < 0x18);

    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30[i].unk1A == 0 && D_8017DB30[i].unk8 == 1 && D_8017DB30[i].unkA < min) {
            min = (u8)D_8017DB30[i].unkA;
            g->unkF = i;
        }
    }

    if (min == 0x18) {
        for (i = 0; i < 0x18; i++) {
            if (D_8017DB30[i].unk1A == 0) {
                if (D_8017DB30[i].unkA < min) {
                    min = (u8)D_8017DB30[i].unkA;
                    g->unkF = i;
                    goto found;
                }
            }
        }
        g->unkF = 0xFF;
        goto end;
    }

found:
    for (i = 0; i < 0x18; i++) {
        val = D_8017DB30[i].unkA;
        if (min < val) {
            D_8017DB30[i].unkA = val - 1;
        }
    }
    g->unk0 = g->unk0 - 1;
end:
    return g->unkF;
}
