#include "ctx.h"

typedef struct Thing {
    u8 unk00[0x10];
    s8 timer;                           // frames left; 0 = free slot
    s8 unk11;
    s8 owner;                           // D_800E6A20_zako slot of the throwing zako (-1 = none)
    s8 unk13;
} Thing;

typedef struct Obj {
    u8 unk00[0x5C];
    s16 animFrame;                      // 0x5C object header animFrame
    s16 unk5E;
    s16 unk60;
    s16 dirY;                           // 0x62 object header dir.vy (zako.h:32 SVECTOR dir); zeroed here, Matrix_FromDirXZ_80014824 reads only dir[0]/dir[2]
    s16 unk64;
    s16 unk66;
} Obj;

extern s16 D_800E78A0_zakoCount;
extern u8 D_800E6A20_zako[];
extern s32 D_8013F8B0_type16ShotCount;
extern Thing *D_8013F8B4_type16Shots;
extern Obj D_8013F8B8_type16ShotModel;

extern void Zako_SetTypeModel_80052058(Obj *, int);
extern void Zako_GetAnimTable_800520C8(Obj *, int);
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type16_UpdateShots_8013DAFC(void);

// The shot pool reuses the unused tail of the ZAKO array: 20-byte entries from slot D_800E78A0_zakoCount on.
void ZakoAI_Type16_InitShots_8013D77C(void) {
    s32 i;

    D_8013F8B4_type16Shots = (Thing *)&D_800E6A20_zako[D_800E78A0_zakoCount * 0xE4];
    D_8013F8B0_type16ShotCount = (u32)((0x10 - D_800E78A0_zakoCount) * 0xE4) / 20;
    if (D_8013F8B0_type16ShotCount >= 0x21) {
        D_8013F8B0_type16ShotCount = 0x20;
    }

    for (i = D_8013F8B0_type16ShotCount - 1; i >= 0; i--) {
        D_8013F8B4_type16Shots[i].timer = 0;
        D_8013F8B4_type16Shots[i].unk11 = 0;
        D_8013F8B4_type16Shots[i].owner = -1;
    }

    Zako_SetTypeModel_80052058(&D_8013F8B8_type16ShotModel, 0x6D);
    Zako_GetAnimTable_800520C8(&D_8013F8B8_type16ShotModel, 0x6D);
    D_8013F8B8_type16ShotModel.animFrame = 0;
    D_8013F8B8_type16ShotModel.unk66 = 3;
    D_8013F8B8_type16ShotModel.dirY = 0;
    Zako_AddFrameHook_800575A8(ZakoAI_Type16_UpdateShots_8013DAFC);
}
