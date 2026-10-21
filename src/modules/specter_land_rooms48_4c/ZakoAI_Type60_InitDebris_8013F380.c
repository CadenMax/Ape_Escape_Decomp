#include "ctx.h"
#include "specterride.h"

extern ZakoDebris D_80142C40_type60Debris[16];
extern void ZakoAI_Type60_UpdateDebris_8013F618(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_SetTypeModel_80052058(ZakoDebris *, s32);
extern void Zako_GetAnimTable_800520C8(ZakoDebris *, s32);

void ZakoAI_Type60_InitDebris_8013F380(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (Zako_AddFrameHook_800575A8(&ZakoAI_Type60_UpdateDebris_8013F618) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;

        for (; i < 0x10; i++) {
            Zako_SetTypeModel_80052058(&D_80142C40_type60Debris[i], 0xB5);
            Zako_GetAnimTable_800520C8(&D_80142C40_type60Debris[i], 0xB5);
            D_80142C40_type60Debris[i].animFrame = 0;
            D_80142C40_type60Debris[i].unk62 = 0;
            D_80142C40_type60Debris[i].unk60 = 0;
            D_80142C40_type60Debris[i].unk64 = scale;
            D_80142C40_type60Debris[i].unk66 = mode;
        }
    }
}
