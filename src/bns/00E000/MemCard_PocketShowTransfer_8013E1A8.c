#include "ctx.h"

typedef struct UnkStruct8013E1A8 {
    char unk0[0x110];
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} UnkStruct8013E1A8;

extern UnkStruct8013E1A8 *D_800E394C_cardPocketImage;
extern s16 D_8013F614_counts;
extern s16 D_8013F2B4_notPocketStation;

extern void func_80021EE8(s32, s32 *, s32 *);
extern void func_80143F84(s32, s32, s32);
extern void McxSync_8014239C(s32, s32 *, s32 *);

s32 MemCard_PocketShowTransfer_8013E1A8(s32 reset) {
    s32 cmd;
    s32 result;
    s32 *p;
    s32 i;

    if (reset != 0) {
        p = &D_800E394C_cardPocketImage->unk120;
        D_800E394C_cardPocketImage->unk128 = D_8013F614_counts;
        for (i = 4; i >= 0; i--) {
            *p-- = 0;
        }
    }
    if (D_8013F2B4_notPocketStation != 0) {
        return 0;
    }
    func_80021EE8(0, &cmd, &result);
    func_80143F84(0, 1, 0x3C);
    McxSync_8014239C(0, &cmd, &result);
    return 0;
}
