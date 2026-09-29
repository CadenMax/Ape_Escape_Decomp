#include "ctx.h"

typedef struct Unk800EC410 {
    u8 pad[0x8100];
    u32 unk8100;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern u8 D_800E78A4_zakoMask;

extern void func_80059B28(void);
extern void Zako_UpdateAll_800511C4(void);
extern void func_8005E030(s32, s32);
extern void Zako_DrawAll_80051554(void);
extern void Zako_RunSpawners_80050B24(void);

// Per-frame driver for the minor enemies ("ZAKO" in the developer menu), called
// by Game_InGame. Skipped entirely while D_800E78A4_zakoMask (the menu's "Mask")
// is set. Otherwise: update (Zako_UpdateAll, unless D_800EC410+0x8100 bit 2),
// draw (Zako_DrawAll) and spawn points (Zako_RunSpawners).
void Zako_Update_80050C54(void) {
    func_80059B28();
    if (D_800E78A4_zakoMask == 0) {
        if (!(D_800EC410.unk8100 & 4)) {
            Zako_UpdateAll_800511C4();
        }
        func_8005E030(1, 0x10A0F0);
        Zako_DrawAll_80051554();
        Zako_RunSpawners_80050B24();
    }
}
