#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

void ZakoAI_Type20_ResetSegmentHomes_8013E600(void) {
    s32 i;

    for (i = D_800E78A0_zakoCount - 1; i >= 0; i--) {
        if (D_800E6A20_zako[i].type == 0x1A && ((D_800E6A20_zako[i].flags.w >> 4) & 1)) {
            D_800E6A20_zako[i].homeY = D_800E6A20_zako[i].posY;
        }
    }
}
