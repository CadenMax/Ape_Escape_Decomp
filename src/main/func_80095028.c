#include "ctx.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x80FC];
    s32 unk8100;
    u8 pad8104[0x26];
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern s16 D_800B38A4;
extern s16 D_800B38A6;
extern s32 Stage_IsTimed_80097758(void);
extern void func_80011F6C(s32);

s32 func_80095028(void) {
    D_800B38A6 = 0x5A;
    if (Stage_IsTimed_80097758() == 0) {
        D_800EC410.unk8100 = 0;
        D_800B38A4 = 0;
    } else if (D_800EC410.unk812A != 3) {
        D_800EC410.unk8100 = 0;
        D_800B38A4 = 2;
    } else {
        D_800B38A4 = 1;
    }
    if ((D_800EC410.unk812C != 0x1F) && (D_800EC410.unk812E != 0x4E) &&
        (D_800EC410.unk812E != 0x56) && (D_800EC410.unk812C != 0x21)) {
        func_80011F6C((D_800EC410.unk0 % 5) + 4);
    }
    return 0;
}
