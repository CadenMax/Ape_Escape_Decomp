#include "ctx.h"
#include "card.h"

extern s32 D_800DFD80_saveFlags[0x20];
extern CardSlot D_800E00D8_save;

extern void Mechanisms_SaveRoomStates_8005AE18(void);
extern void Mechanisms_WriteSaveProgress_8005B4A0(void);

// Runs Mechanisms_SaveRoomStates_8005AE18 and Mechanisms_WriteSaveProgress_8005B4A0, then copies the save flag words D_800DFD80_saveFlags (Save_SetFlag_800963D4) into the save block D_800E00D8_save +0x5E4; called by Save_Commit and by Game_InGame before leaving play.
s32 Save_StoreFlags_80095DCC(void) {
    s32 i;

    Mechanisms_SaveRoomStates_8005AE18();
    Mechanisms_WriteSaveProgress_8005B4A0();

    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.flags[i] = D_800DFD80_saveFlags[i];
    }

    return 0;
}
