#include "ctx.h"

typedef struct {
    s32 unk0[0x179];
    s32 unk5E4[0x20];
} Struct800E00D8;

extern s32 D_800DFD80[0x20];
extern Struct800E00D8 D_800E00D8;

extern void Gimmicks_SaveRoomStates_8005AE18(void);
extern void Gimmicks_WriteSaveProgress_8005B4A0(void);

// Runs func_8005AE18 and func_8005B4A0 (which record gimmick entry flags and progress bytes, Save_SetFlag / Save_SetProgressByte) and copies the D_800DFD80 flag words into the save block D_800E00D8 +0x5E4; called by Game_InGame and Save_Commit.
s32 func_80095DCC(void) {
    s32 i;

    Gimmicks_SaveRoomStates_8005AE18();
    Gimmicks_WriteSaveProgress_8005B4A0();
    for (i = 0; i < 0x20; i++) {
        D_800E00D8.unk5E4[i] = D_800DFD80[i];
    }
    return 0;
}
