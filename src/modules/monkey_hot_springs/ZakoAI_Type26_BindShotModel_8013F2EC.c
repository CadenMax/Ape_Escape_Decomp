#include "ctx.h"
#include "zako.h"

typedef struct Unk60 {
    u8 unk0[6];
    s16 unk6;
} Unk60;

// dst is the shot target D_80141380_type26ShotModel, not a Zako slot
typedef struct Unk8013F2EC {
    u8 unk00[0x24];
    s32 posX;                           // 0x24 Zako.posX
    s32 posY;                           // 0x28 Zako.posY
    s32 posZ;                           // 0x2C Zako.posZ
    u8 unk30[0x2C];
    s16 animFrame;                      // 0x5C Zako.animFrame
    s16 unk5E;
    Unk60 dir;                          // 0x60 Zako.dir (SVECTOR facing)
} Unk8013F2EC;

extern void Zako_SetTypeModel_80052058(Unk8013F2EC *, void *);
extern void Zako_GetAnimTable_800520C8(Unk8013F2EC *, void *);

void ZakoAI_Type26_BindShotModel_8013F2EC(Zako *src, Unk8013F2EC *dst, void *asset) {
    Zako_SetTypeModel_80052058(dst, asset);
    Zako_GetAnimTable_800520C8(dst, asset);
    dst->animFrame = 0;
    dst->dir.unk6 = 3;
    dst->dir = *(Unk60 *)&src->dir;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}
