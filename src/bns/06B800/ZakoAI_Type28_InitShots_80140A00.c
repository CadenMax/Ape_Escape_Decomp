#include "ctx.h"

typedef struct Unk801440F0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s32 unk10;
} Unk801440F0;

extern Unk801440F0 D_801440F0_type28Shots[8];
extern u8 D_80144190_type28ShotModel[];

extern void ZakoAI_Type28_LoadShotModel_80140898(s32 arg0, u8 *arg1, s32 arg2);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));
extern void ZakoAI_Type28_UpdateShots_80140CAC(void);

void ZakoAI_Type28_InitShots_80140A00(s32 arg0) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_80140898(arg0, D_80144190_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_801440F0_type28Shots[i].unkC = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_80140CAC);
}
