#include "ctx.h"
#include "zako.h"

typedef struct Blob8 {
    u8 b[8];
} Blob8;

typedef struct Entity {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[0x2C];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ Blob8 unk60;
} Entity;

extern void Zako_LoadModel_80052058(Entity *, void *);
extern void Zako_LoadAnims_800520C8(Entity *, void *);

void ZakoAI_Type28_SetupShotModel_8013EC38(Zako *src, Entity *dst, void *model) {
    Zako_LoadModel_80052058(dst, model);
    Zako_LoadAnims_800520C8(dst, model);
    dst->unk5C = 0;
    *(s16 *)((u8 *)dst + 0x66) = 3;
    dst->unk60 = *(Blob8 *)&src->dir;
    dst->unk24 = src->posX;
    dst->unk28 = src->posY;
    dst->unk2C = src->posZ;
}
