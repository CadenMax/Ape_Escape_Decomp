#include "ctx.h"

typedef struct Unk80141738 {
    s8 unk_0[0xC];
    s16 unk_C;
    s16 unk_E;
    s32 unk_10;
} Unk80141738;

extern Unk80141738 D_80141738_type42Shots[];

extern void ZakoAI_Type42_UpdateShots_8013DA0C(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void ZakoAI_Type42_InitShots_8013DC14(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_80141738_type42Shots[i].unk_C = 0;
    }
    Zako_AddFrameHook_800575A8(ZakoAI_Type42_UpdateShots_8013DA0C);
}
