#include "ctx.h"
#include "zako.h"

typedef struct Unk60 {
    u8 unk0[6];
    s16 unk6;
} Unk60;

// dst is the shot target D_80141380_type26ShotModel, not a Zako slot
typedef struct Unk8013F2EC {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x2C];
    s16 unk5C;
    s16 unk5E;
    Unk60 unk60;
} Unk8013F2EC;

extern void Zako_LoadModel_80052058(Unk8013F2EC *, void *);
extern void Zako_LoadAnims_800520C8(Unk8013F2EC *, void *);

void ZakoAI_Type26_BindShotModel_8013F2EC(Zako *src, Unk8013F2EC *dst, void *asset) {
    Zako_LoadModel_80052058(dst, asset);
    Zako_LoadAnims_800520C8(dst, asset);
    dst->unk5C = 0;
    dst->unk60.unk6 = 3;
    dst->unk60 = *(Unk60 *)&src->dir;
    dst->unk24 = src->posX;
    dst->unk28 = src->posY;
    dst->unk2C = src->posZ;
}
