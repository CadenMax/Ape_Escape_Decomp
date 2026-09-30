#include "ctx.h"
#include "game.h"

extern s16 D_800EC388;
extern u16 D_800AE9D0;
extern Game D_800EC410;
extern u8 D_800F5281;
extern void Items_Drop_80083B78(s32, s32, s32, s32);

// // D_800AF430[0x11] also holds 0x8013D914. That entry is Jungle River's ZakoAI_Type11_Update.
void FinalGet_OrbDropItem_8013D914(s32 arg0) {
    s32 var_a2;
    u32 temp;

    var_a2 = 1;
    if (D_800EC388 >= 3) {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        if ((temp >> 8) & 1) {
            var_a2 = 6;
            if (D_800EC410.unk815C == D_800F5281) {
                var_a2 = 3;
            }
        }
    }
    Items_Drop_80083B78(var_a2, arg0, 3, 0);
}
