#include "ctx.h"

typedef struct Unk800DFEC0 {
    u8 unk0[0x18];
} Unk800DFEC0;

typedef struct Big {
    u8 pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    u16 unk8130;
    u8 pad8132[2];
    u8 unk8134;
    u8 pad8135[0x816E - 0x8135];
    s16 unk816E;
    u8 pad8170[0x4];
    u8 unk8174[8];
} Big;

extern Big D_800EC410;
extern Unk800DFEC0 D_800DFEC0[];
extern Unk800DFEC0 D_800DFFE0[];
extern u8 D_800DF8E0[][8];
extern u8 D_800DFD70;

extern s32 Stage_IsTimed_80097758(void);
extern void func_800334E8(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void func_8005AE18(void);
extern void func_8005B4A0(void);
extern void Items_StoreCollected_800848BC(void);
extern void func_800509EC(void);

s32 func_8009708C(s32 arg0) {
    s16 i;
    s16 j;
    s16 idx;

    func_8005AE18();
    func_8005B4A0();
    if (D_800EC410.unk812E == 0x45 && D_800EC410.unk8134 == 6) {
        if (Stage_IsTimed_80097758() == 0) {
            D_800DFD70 = D_800EC410.unk816E;
        }
        return 0;
    }
    Items_StoreCollected_800848BC();
    func_800509EC();
    func_800334E8();
    idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
    for (i = 0; i < 8; i++) {
        D_800DFEC0[idx].unk0[i] = D_800EC410.unk8174[i];
    }
    if (arg0 == 0x45 && Level_FirstRoom_8009772C(D_800EC410.unk812C) == D_800EC410.unk812E && D_800EC410.unk8134 == 6) {
        if (Stage_IsTimed_80097758() != 0) {
            if (D_800EC410.unk812C == 0x1C) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0[0].unk0[j] = D_800DFEC0[0].unk0[j];
                }
            } else if (D_800EC410.unk812C == 0x1B) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0[1].unk0[j] = D_800DFEC0[0].unk0[j];
                    D_800DFFE0[2].unk0[j] = D_800DFEC0[1].unk0[j];
                    D_800DFFE0[3].unk0[j] = D_800DFEC0[2].unk0[j];
                    D_800DFFE0[4].unk0[j] = D_800DFEC0[3].unk0[j];
                    D_800DFFE0[5].unk0[j] = D_800DFEC0[4].unk0[j];
                }
            }
        } else {
            for (i = 0; i < D_800EC410.unk8130; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DF8E0[Level_FirstRoom_8009772C(D_800EC410.unk812C) + i][j] = D_800DFEC0[i].unk0[j];
                }
            }
            D_800DFD70 = D_800EC410.unk816E;
        }
    }
    return 0;
}
