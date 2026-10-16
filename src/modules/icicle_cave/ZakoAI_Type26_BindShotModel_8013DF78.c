#include "ctx.h"

typedef struct Blk8 {
    u8 b[8];
} Blk8;

typedef struct Obj {
    u8 pad00[0x24];
    s32 posX;                           // 0x24 Zako.posX
    s32 posY;                           // 0x28 Zako.posY
    s32 posZ;                           // 0x2C Zako.posZ
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C Zako.animFrame
    s16 unk5E;
    union {
        Blk8 blk;
        struct {
            s16 a;
            s16 b;
            s16 c;
            s16 d;
        } h;
    } u60;
} Obj;

extern void Zako_SetTypeModel_80052058(Obj *, void *);
extern void Zako_GetAnimTable_800520C8(Obj *, void *);

void ZakoAI_Type26_BindShotModel_8013DF78(Obj *src, Obj *dst, void *modelId) {
    Zako_SetTypeModel_80052058(dst, modelId);
    Zako_GetAnimTable_800520C8(dst, modelId);
    dst->animFrame = 0;
    dst->u60.h.d = 3;
    dst->u60.blk = src->u60.blk;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}
