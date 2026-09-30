#include "ctx.h"

typedef struct Unk8013F124 {
    char unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    char unk68[0x20];
} Unk8013F124;

extern Unk8013F124 D_80145280_type57Debris[20];
extern void ZakoAI_Type57_UpdateDebris_8013F4B4(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_LoadModel_80052058(Unk8013F124 *, s32);
extern void Zako_LoadAnims_800520C8(Unk8013F124 *, s32);

void ZakoAI_Type57_InitDebris_8013F124(void) {
    s32 mode;
    s32 i;
    s16 scale;
    s16 flag;

    if (Zako_AddFrameHook_800575A8(ZakoAI_Type57_UpdateDebris_8013F4B4) == 1) {
        i = 0;
        scale = 0x1000;
        flag = 3;
        do {
            mode = (i & 1) + 0xA1;
            Zako_LoadModel_80052058(&D_80145280_type57Debris[i], mode);
            Zako_LoadAnims_800520C8(&D_80145280_type57Debris[i], mode);
            D_80145280_type57Debris[i].unk5C = 0;
            D_80145280_type57Debris[i].unk62 = 0;
            D_80145280_type57Debris[i].unk60 = 0;
            D_80145280_type57Debris[i].unk64 = scale;
            D_80145280_type57Debris[i].unk66 = flag;
            i++;
        } while (i < 20);
    }
}
