#include "ctx.h"
#include "zakoshots.h"

extern ZakoType57Debris D_80145280_type57Debris[20];
extern void ZakoAI_Type57_UpdateDebris_8013F4B4(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_SetTypeModel_80052058(ZakoType57Debris *, s32);
extern void Zako_GetAnimTable_800520C8(ZakoType57Debris *, s32);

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
            Zako_SetTypeModel_80052058(&D_80145280_type57Debris[i], mode);
            Zako_GetAnimTable_800520C8(&D_80145280_type57Debris[i], mode);
            D_80145280_type57Debris[i].animFrame = 0;
            D_80145280_type57Debris[i].unk60.vy = 0;
            D_80145280_type57Debris[i].unk60.vx = 0;
            D_80145280_type57Debris[i].unk60.vz = scale;
            D_80145280_type57Debris[i].unk60.pad = flag;
            i++;
        } while (i < 20);
    }
}
