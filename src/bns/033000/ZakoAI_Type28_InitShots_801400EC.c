#include "ctx.h"

typedef struct Unk801411A0 {
    s8 unk0[0xC];
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Unk801411A0;

extern Unk801411A0 D_801411A0_type28Shots[];
extern u8 D_80141240_type28ShotModel[];

extern void ZakoAI_Type28_LoadShotModel_8013FF84(s32 arg0, u8 *arg1, s32 arg2);
extern void Zako_AddFrameHook_800575A8(void *arg0);
extern void ZakoAI_Type28_UpdateShots_801403C0(void);

void ZakoAI_Type28_InitShots_801400EC(s32 arg0) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_8013FF84(arg0, D_80141240_type28ShotModel, 0x83);
    for (i = 7; i >= 0; i--) {
        D_801411A0_type28Shots[i].unkC = 0;
    }
    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_801403C0);
}
