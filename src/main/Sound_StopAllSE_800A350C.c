#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 pad_A[0x1A - 0xA];
    u16 unk1A;
    u8 pad_1C[0x66 - 0x1C];
} StructE370; /* 0x66 */

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 pad_C[4];
} SubF3F4; /* 0x10 */

typedef struct {
    SubF3F4 unk0[0x18];
    u8 pad_180[0xC];
    s16 unk18C;
    s16 unk18E;
} StructF3F4;

typedef struct {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
    u8 pad_28[0xE3 - 0x28];
    u8 unkE3;
    u8 pad_E4;
    u8 unkE5;
    u8 pad_E6[4];
    s16 unkEA;
    s16 unkEC;
    u8 pad_EE[0x100 - 0xEE];
    u8 unk100, unk101;
    u8 pad102[0x12];
    s32 unk114;
    u8 pad_118[8];
} StructF3F8; /* 0x120 */

extern s32 func_800A1478(void);
extern void func_8009D87C(s32);
extern StructE370 D_800E08B0[];
extern StructF3F4 *D_800E1934;
extern StructF3F8 D_800F5B80[];

/* Stops every active voice (24 = SPU voice count). The Sound Test binds it to
 * Select, labelled "Select  All Se Stop". Nonzero arg0 also clears state. */
void Sound_StopAllSE_800A350C(s16 arg0) {
    StructF3F8 *p = D_800F5B80;
    u8 i;

    if (func_800A1478() != 0) {
        return;
    }
    for (i = 0; i < 0x18; i++, p++) {
        if (D_800E08B0[i].unk1A != 0) {
            D_800E08B0[i].unk8 = 1;
            if (arg0 != 0) {
                D_800E1934->unk0[i].unk8 = 0;
                D_800E1934->unk0[i].unkA = 0;
                D_800E08B0[i].unk0 = 0;
            }
            if (i < 0x10) {
                D_800E1934->unk18C = 1 << i;
            } else {
                D_800E1934->unk18E = 1 << (i - 0x10);
            }
            func_8009D87C(2);
        }
        if (p->unk26 != 0) {
            p->unk114 = 0;
            p->unk26 = 0;
            p->unk27 = 0;
            p->unk101 = 0;
            p->unk100 = 0;
            p->unkEC = 0;
            p->unkEA = 0;
            p->unkE5 = 0;
            p->unkE3 = 0;
        }
    }
}
