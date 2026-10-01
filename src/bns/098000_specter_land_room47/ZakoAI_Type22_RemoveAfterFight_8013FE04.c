#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern s32 Zako_FindSlotByType_800569E4(s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);

void ZakoAI_Type22_RemoveAfterFight_8013FE04(void) {
    s32 slot;

    slot = Zako_FindSlotByType_800569E4(0x22, 1);
    if (slot != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[slot], 0);
    }
}
