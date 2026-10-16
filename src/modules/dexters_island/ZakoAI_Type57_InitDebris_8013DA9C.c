#include "ctx.h"

typedef struct Unk8013 {
    u8 unk00[0x5C];
    s16 animFrame;                      // 0x5C animation frame (Zako.animFrame offset)
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 unk68[0x20];
} Unk8013;

extern Unk8013 D_80142CE0_type57Debris[];
extern void ZakoAI_Type57_UpdateDebris_8013DE2C(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_SetTypeModel_80052058(Unk8013 *, s32);
extern void Zako_GetAnimTable_800520C8(Unk8013 *, s32);

void ZakoAI_Type57_InitDebris_8013DA9C(void) {
    s32 v;
    s32 i;
    s32 scale;
    s32 mode;

    if (Zako_AddFrameHook_800575A8(ZakoAI_Type57_UpdateDebris_8013DE2C) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;
        do {
            Unk8013 *p = &D_80142CE0_type57Debris[i];
            v = (i & 1) + 0xA1;
            Zako_SetTypeModel_80052058(p, v);
            Zako_GetAnimTable_800520C8(p, v);
            p->animFrame = 0;
            p->unk62 = 0;
            p->unk60 = 0;
            p->unk64 = scale;
            p->unk66 = mode;
            i++;
        } while (i < 0x14);
    }
}
