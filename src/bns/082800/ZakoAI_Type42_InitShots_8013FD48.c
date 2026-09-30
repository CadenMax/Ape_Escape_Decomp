#include "ctx.h"

typedef struct Unk80144640 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Unk80144640;

extern Unk80144640 D_80144640_type42Shots[4];

extern void ZakoAI_Type42_UpdateShots_8013FB40(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void ZakoAI_Type42_InitShots_8013FD48(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_80144640_type42Shots[i].unkC = 0;
    }
    Zako_AddFrameHook_800575A8(ZakoAI_Type42_UpdateShots_8013FB40);
}
