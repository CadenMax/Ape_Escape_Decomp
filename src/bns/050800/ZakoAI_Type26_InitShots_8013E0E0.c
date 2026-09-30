#include "ctx.h"

typedef struct Unk801421D0 {
    s8 unk0[0xC];
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Unk801421D0;

extern Unk801421D0 D_801421D0_type26Shots[];
extern u8 D_80142270_type26ShotModel[];

extern void ZakoAI_Type26_BindShotModel_8013DF78(s32 arg0, u8 *arg1, s32 arg2);

void ZakoAI_Type26_InitShots_8013E0E0(s32 arg0) {
    s32 i;

    ZakoAI_Type26_BindShotModel_8013DF78(arg0, D_80142270_type26ShotModel, 0x83);
    for (i = 7; i >= 0; i--) {
        D_801421D0_type26Shots[i].unkC = 0;
    }
}
