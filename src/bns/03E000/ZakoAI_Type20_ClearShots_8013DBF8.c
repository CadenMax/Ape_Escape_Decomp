#include "ctx.h"

typedef struct Unk8013 {
    u8 unk0[0x10];
    u8 unk10;
    u8 unk11[3];
} Unk8013;

extern Unk8013 D_80141418_type1AShots[];
extern void ZakoAI_Type20_UpdateShots_8013DDD8(void);
extern void Zako_AddFrameHook_800575A8(void *);

void ZakoAI_Type20_ClearShots_8013DBF8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_80141418_type1AShots[i].unk10 = 0;
    }
    Zako_AddFrameHook_800575A8(ZakoAI_Type20_UpdateShots_8013DDD8);
}
