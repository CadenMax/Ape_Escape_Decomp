#include "ctx.h"
#include "zako.h"

typedef struct Unk80141758 {
    char pad0[0xC];
    s16 timer;                          // 0x0C ZakoType28Shot.timer; 0 = free
    char padE[6];
} Unk80141758;

extern Unk80141758 D_80141758_type28Shots[];
extern u8 D_801417F8_type28ShotModel[];

extern void ZakoAI_Type28_SetupShotModel_8013EC38(Zako *, u8 *, s32);
extern void Zako_AddFrameHook_800575A8(void (*)(void));
extern void ZakoAI_Type28_UpdateShots_8013F044(void);

void ZakoAI_Type28_InitShots_8013EDA0(Zako *z) {
    s32 i;

    ZakoAI_Type28_SetupShotModel_8013EC38(z, D_801417F8_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_80141758_type28Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type28_UpdateShots_8013F044);
}
