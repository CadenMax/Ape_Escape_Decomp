#include "ctx.h"

typedef struct UnkStruct8013E1A8 {
    char unk0[0x110];
    s32 lives;                          // PKT count added to Game.lives on item transfer
    s32 slingAmmoGuided;                // PocketStation count moved into Gadgets.slingAmmoGuided
    s32 slingAmmoFlash;                 // PocketStation count moved into Gadgets.slingAmmoFlash
    s32 slingGuidedMax;                 // PocketStation count moved into Game.slingGuidedMax
    s32 slingFlashMax;                  // PocketStation count moved into Game.slingFlashMax; the reset loop zeroes +0x110..+0x120 from here down
    s32 unk124;
    s32 monkeysCaught;                  // total monkeys caught (D_8013F614_counts[0] = Save_TotalMonkeysCaught_80096390(0)), sent to the PocketStation
} UnkStruct8013E1A8;

extern UnkStruct8013E1A8 *D_800E394C_cardPocketImage;
extern s16 D_8013F614_counts;
extern s16 D_8013F2B4_notPocketStation;

extern void MemCardSync(s32, s32 *, s32 *);
extern void func_80143F84(s32, s32, s32);
extern void McxSync_8014239C(s32, s32 *, s32 *);

s32 CardMenu_PocketShowTransfer_8013E1A8(s32 reset) {
    s32 cmd;
    s32 result;
    s32 *p;
    s32 i;

    if (reset != 0) {
        p = &D_800E394C_cardPocketImage->slingFlashMax;
        D_800E394C_cardPocketImage->monkeysCaught = D_8013F614_counts;

        for (i = 4; i >= 0; i--) {
            *p-- = 0;
        }
    }

    if (D_8013F2B4_notPocketStation != 0) {
        return 0;
    }

    MemCardSync(0, &cmd, &result);
    func_80143F84(0, 1, 0x3C);
    McxSync_8014239C(0, &cmd, &result);
    return 0;
}
