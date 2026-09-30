#include "ctx.h"

typedef struct Unk80142C40 {
    s8 unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s8 unk68[0x20];
} Unk80142C40;

extern Unk80142C40 D_80142C40_type60Debris[16];
extern void ZakoAI_Type60_UpdateDebris_8013F618(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_LoadModel_80052058(Unk80142C40 *, s32);
extern void Zako_LoadAnims_800520C8(Unk80142C40 *, s32);

void ZakoAI_Type60_InitDebris_8013F380(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (Zako_AddFrameHook_800575A8(&ZakoAI_Type60_UpdateDebris_8013F618) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;
        for (; i < 0x10; i++) {
            Zako_LoadModel_80052058(&D_80142C40_type60Debris[i], 0xB5);
            Zako_LoadAnims_800520C8(&D_80142C40_type60Debris[i], 0xB5);
            D_80142C40_type60Debris[i].unk5C = 0;
            D_80142C40_type60Debris[i].unk62 = 0;
            D_80142C40_type60Debris[i].unk60 = 0;
            D_80142C40_type60Debris[i].unk64 = scale;
            D_80142C40_type60Debris[i].unk66 = mode;
        }
    }
}
