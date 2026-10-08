#include "ctx.h"
#include "zako.h"

typedef struct Blob8 {
    u8 b[8];
} Blob8;

typedef struct Entity {
    u8 unk00[0x24]; // 0x00
    s32 posX;                           // 0x24 position (Zako.posX offset)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 unk30[0x2C]; // 0x30
    s16 animFrame;                      // 0x5C Zako.animFrame offset
    s16 unk5E; // 0x5E
    Blob8 dir;                          // 0x60 facing (Zako.dir offset)
} Entity;

extern void Zako_SetTypeModel_80052058(Entity *, void *);
extern void Zako_GetAnimTable_800520C8(Entity *, void *);

void ZakoAI_Type28_SetupShotModel_8013EC38(Zako *src, Entity *dst, void *model) {
    Zako_SetTypeModel_80052058(dst, model);
    Zako_GetAnimTable_800520C8(dst, model);
    dst->animFrame = 0;
    *(s16 *)((u8 *)dst + 0x66) = 3;
    dst->dir = *(Blob8 *)&src->dir;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}
