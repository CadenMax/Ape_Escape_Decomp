#include "ctx.h"

typedef struct {
    u16 unk0;
    u8  pad2[0x14];
    u8  unk16;
    u8  pad17[9];
} Unk509ECEntry;

typedef struct {
    s32 unk0;
    Unk509ECEntry *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Unk800E7890;

typedef struct {
    u8  pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    u8  pad8130[0x38];
    s16 unk8168;
} Unk800EC410;

extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800EC410 D_800EC410;
extern s32 D_800B8DC0[];
extern s32 D_800A5040;

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(s32 *);
extern s32 func_800505A0(s32);
extern void func_80054A28(s32 *);

void func_800509EC(void) {
    s32 sp10;
    Unk509ECEntry *base;
    s32 i;
    s32 idx;
    s32 tmp;

    base = D_800E7890_zakoCtl.unk4;
    if (D_800EC410.unk812C == 0x20) {
        D_800EC410.unk8168 = 0;
        return;
    }
    if (D_800E7890_zakoCtl.unkC != 0) {
        idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
        if (idx >= 8) {
            func_800A3800(&D_800A5040);
            idx = 0;
        }
        sp10 = 0;
        if (D_800E7890_zakoCtl.unkC > 0) {
            for (i = D_800E7890_zakoCtl.unkC - 1; i >= 0; i--) {
                if (func_800505A0(base[i].unk0) == 0) {
                    tmp = sp10 * 2;
                    sp10 = tmp;
                    if (base[i].unk16 == 0) {
                        sp10 = tmp | 1;
                    }
                }
            }
        }
        func_80054A28(&sp10);
        D_800B8DC0[idx] = sp10;
    }
}
