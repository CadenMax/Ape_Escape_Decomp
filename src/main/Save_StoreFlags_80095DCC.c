#include "ctx.h"

typedef struct {
    s32 unk0[0x179];
    s32 unk5E4[0x20];
} Struct800E00D8;

extern s32 D_800DFD80_saveFlags[0x20];
extern Struct800E00D8 D_800E00D8_save;

extern void Gimmicks_SaveRoomStates_8005AE18(void);
extern void Gimmicks_WriteSaveProgress_8005B4A0(void);

// // Runs Gimmicks_SaveRoomStates_8005AE18 and Gimmicks_WriteSaveProgress_8005B4A0, then copies the save flag words D_800DFD80_saveFlags (Save_SetFlag_800963D4) into the save block D_800E00D8_save +0x5E4; called by Save_Commit and by Game_InGame before leaving play.
s32 Save_StoreFlags_80095DCC(void) {
    s32 i;

    Gimmicks_SaveRoomStates_8005AE18();
    Gimmicks_WriteSaveProgress_8005B4A0();
    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.unk5E4[i] = D_800DFD80_saveFlags[i];
    }
    return 0;
}
