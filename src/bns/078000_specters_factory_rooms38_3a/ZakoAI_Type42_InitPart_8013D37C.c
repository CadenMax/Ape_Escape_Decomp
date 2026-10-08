#include "ctx.h"
#include "zako.h"

typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

typedef struct UnkDst {
    u8 pad00[0x24];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C animation frame
    s16 unk5E;
    union {
        Bytes8 raw;
        struct {
            s16 h0;
            s16 h2;
            s16 h4;
            s16 h6;
        } h;
    } dir;                              // 0x60 facing, copied from the zako's dir
} UnkDst;

extern void Zako_SetTypeModel_80052058(UnkDst *, s32);
extern void Zako_GetAnimTable_800520C8(UnkDst *, s32);

void ZakoAI_Type42_InitPart_8013D37C(Zako *src, UnkDst *dst, s32 id)
{
    Zako_SetTypeModel_80052058(dst, id);
    Zako_GetAnimTable_800520C8(dst, id);
    dst->animFrame = 0;
    dst->dir.h.h6 = 3;
    dst->dir.raw = *(Bytes8 *)&src->dir;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}
