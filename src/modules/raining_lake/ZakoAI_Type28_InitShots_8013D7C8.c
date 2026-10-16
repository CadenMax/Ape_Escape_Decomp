#include "ctx.h"

typedef struct Unk8013F2A0 {
    u8 unk0[0xC];
    s16 timer;                          // 0x0C ZakoType28Shot.timer; 0 = free
    u8 unkE[6];
} Unk8013F2A0;

extern Unk8013F2A0 D_8013F2A0_type28Shots[];
extern u8 D_8013F340_type28ShotModel[];

extern void ZakoAI_Type28_LoadShotModel_8013D660(s32 arg0, u8 *arg1, s32 arg2);
extern void Zako_AddFrameHook_800575A8(void *arg0);
extern void ZakoAI_Type28_UpdateShots_8013DA94(void);

void ZakoAI_Type28_InitShots_8013D7C8(s32 owner) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_8013D660(owner, D_8013F340_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_8013F2A0_type28Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_8013DA94);
}
