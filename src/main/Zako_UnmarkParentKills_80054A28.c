#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

// // Clears from a room kill mask the spawner bit of the parent of every active type 0x68/0x69 slot; caller Zako_SaveRoomKills_800509EC
void Zako_UnmarkParentKills_80054A28(s32 *killMask) {
    s32 i;

    i = D_800E78A0_zakoCount - 1;
    if (i >= 0) {
        do {
            if (((D_800E6A20_zako[i].flags.w >> 4) & 1) &&
                ((u32)(D_800E6A20_zako[i].type - 0x68) < 2U)) {
                *killMask &= ~(1 << D_800E6A20_zako[D_800E6A20_zako[i].parent].spawner);
            }
            i--;
        } while (i >= 0);
    }
}
