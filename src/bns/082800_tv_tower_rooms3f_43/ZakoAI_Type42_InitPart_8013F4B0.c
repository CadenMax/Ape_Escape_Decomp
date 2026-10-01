#include "ctx.h"
#include "zako.h"

typedef struct UnkBytes8 {
    u8 b[8];
} UnkBytes8;

typedef struct UnkD80144690 {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x2C];
    s16 unk5C;
    u8 unk5E[2];
    UnkBytes8 unk60;
    s16 unk68;
    u8 unk6A[6];
} UnkD80144690;

extern void Zako_LoadModel_80052058(UnkD80144690 *, s32);
extern void Zako_LoadAnims_800520C8(UnkD80144690 *, s32);

void ZakoAI_Type42_InitPart_8013F4B0(Zako *z, UnkD80144690 *part, s32 model) {
    Zako_LoadModel_80052058(part, model);
    Zako_LoadAnims_800520C8(part, model);
    part->unk5C = 0;
    *(s16 *)&part->unk60.b[6] = 3;
    part->unk60 = *(UnkBytes8 *)&z->dir;
    part->unk24 = z->posX;
    part->unk28 = z->posY;
    part->unk2C = z->posZ;
}
