#include "ctx.h"

typedef struct Unk801412E0 {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s32 unk10;
} Unk801412E0; /* size 0x14 */

extern Unk801412E0 D_801412E0_type26Shots[];
extern u8 D_80141380_type26ShotModel[];

extern void ZakoAI_Type26_BindShotModel_8013F2EC(void *, void *, s32);

void ZakoAI_Type26_InitShots_8013F454(void *arg0) {
    s32 i;

    ZakoAI_Type26_BindShotModel_8013F2EC(arg0, D_80141380_type26ShotModel, 0x83);
    for (i = 7; i >= 0; i--) {
        D_801412E0_type26Shots[i].unkC = 0;
    }
}
