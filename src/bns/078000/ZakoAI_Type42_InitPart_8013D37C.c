#include "ctx.h"
#include "zako.h"

typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

typedef struct UnkDst {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    s16 unk5E;
    union {
        Bytes8 raw;
        struct {
            s16 h0;
            s16 h2;
            s16 h4;
            s16 h6;
        } h;
    } unk60;
} UnkDst;

extern void Zako_LoadModel_80052058(UnkDst *, s32);
extern void Zako_LoadAnims_800520C8(UnkDst *, s32);

void ZakoAI_Type42_InitPart_8013D37C(Zako *src, UnkDst *dst, s32 arg2)
{
    Zako_LoadModel_80052058(dst, arg2);
    Zako_LoadAnims_800520C8(dst, arg2);
    dst->unk5C = 0;
    dst->unk60.h.h6 = 3;
    dst->unk60.raw = *(Bytes8 *)&src->dir;
    dst->unk24 = src->posX;
    dst->unk28 = src->posY;
    dst->unk2C = src->posZ;
}
