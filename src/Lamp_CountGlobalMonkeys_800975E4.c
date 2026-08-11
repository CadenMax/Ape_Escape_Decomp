#include "ctx.h"

typedef struct {
    u8 unk0[0x7A];
    u8 unk7A;
    u8 unk7B[0x1D5];
} Unk55C0;

typedef struct {
    u8 unk0[0x812E];
    u16 unk812E;
    u16 unk8130;
} UnkEC410;

extern Unk55C0 D_800E55C0[8];
extern UnkEC410 D_800EC410;
extern s32 func_8009772C(s32);
extern s32 func_80010CC0(s32);
extern u8 *func_80097F68(s32, s32 *);

s32 Lamp_CountGlobalMonkeys_800975E4(void) {
    s32 sp10[2];
    s32 count;
    s32 i;
    s32 j;
    s32 base;
    u8 *p;

    count = 0;
    base = func_8009772C(func_80010CC0(D_800EC410.unk812E));
    for (i = 0; i < (s32) D_800EC410.unk8130; i++) {
        if (D_800EC410.unk812E == base + i) {
            for (j = 0; j < 8; j++) {
                if ((u32) (D_800E55C0[j].unk7A - 2) < 2U) {
                    count++;
                }
            }
        } else {
            p = func_80097F68(base + i, sp10);
            for (j = 0; j < 8; j++) {
                if ((u32) (p[j] - 2) < 2U) {
                    count++;
                }
            }
        }
    }
    return count;
}
