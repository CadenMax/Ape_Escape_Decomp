#include "ctx.h"

typedef struct Unk80142940 {
    s32 unk0;      /* 0x00 */
    s32 unk4;      /* 0x04 */
    s8  unk8;      /* 0x08 */
    s8  unk9;      /* 0x09 */
    u8  unkA;      /* 0x0A */
    u8  unkB;      /* 0x0B */
    s32 unkC;      /* 0x0C */
    s32 unk10;     /* 0x10 */
    s32 unk14;     /* 0x14 */
    s32 unk18;     /* 0x18 */
    s16 unk1C;     /* 0x1C */
    s16 unk1E;     /* 0x1E */
} Unk80142940;

extern Unk80142940 D_80142940_orbs[4];
extern u16 D_800AE9D0_rand1;

extern void Sound_PlaySE_800878D0(s32 arg0);

s32 FinalGet_OrbSpawn_80140020(void) {
    Unk80142940 *orb;
    s32 i;
    u8 flag;

    i = 3;
    orb = D_80142940_orbs;
    flag = 1;
    for (; i >= 0; i--, orb++) {
        if (orb->unkB == 0) {
            orb->unkB = flag;
            orb->unkA = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->unk18 = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->unk1C = ((D_800AE9D0_rand1 >> 2) & 0xC0) - 0x60;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->unk14 = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            orb->unk0 = 0;
            Sound_PlaySE_800878D0(0x8E);
            return 0;
        }
    }
    return 1;
}
