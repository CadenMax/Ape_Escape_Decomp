#include "ctx.h"

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
    u8 pad812E[0x1A];
    u32 unk8148;
    u32 unk814C;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern u32 D_800DFE00[];
extern s32 Stage_IsTimed_80097758(void);

s32 func_800962B0(void) {
    if (Stage_IsTimed_80097758() != 0) {
        if ((D_800EC410.unk812C >= 0x18) && (D_800EC410.unk812C < 0x1E)) {
            D_800EC410.unk814C = D_800DFE00[0x18];
            if (D_800EC410.unk8148 < D_800DFE00[0x18]) {
                D_800DFE00[0x18] = D_800EC410.unk8148;
                return 0;
            }
            return 0;
        }
        D_800EC410.unk814C = D_800DFE00[D_800EC410.unk812C];
        if (D_800EC410.unk8148 < D_800DFE00[D_800EC410.unk812C]) {
            D_800DFE00[D_800EC410.unk812C] = D_800EC410.unk8148;
        }
        return 0;
    }
    return 0;
}
