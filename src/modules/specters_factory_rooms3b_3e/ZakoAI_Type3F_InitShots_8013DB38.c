#include "ctx.h"

typedef struct Unk80141DF0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s16 timer;                          // 0x0C frames alive; 0 = free
    s16 unkE;
    s32 unk10;
} Unk80141DF0;

extern Unk80141DF0 D_80141DF0_type3FShots[];
extern void ZakoAI_Type3F_UpdateShots_8013D974(void);
extern void Zako_AddFrameHook_800575A8(void *);

void ZakoAI_Type3F_InitShots_8013DB38(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_80141DF0_type3FShots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type3F_UpdateShots_8013D974);
}
