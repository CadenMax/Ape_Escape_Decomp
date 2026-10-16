#include "ctx.h"
#include "zako.h"

typedef struct UnkBytes8 {
    u8 b[8];
} UnkBytes8;

typedef struct UnkD80144690 {
    u8 unk00[0x24];
    s32 posX;                           // position (the zako's)
    s32 posY;                           // position
    s32 posZ;                           // position
    u8 unk30[0x2C];
    s16 animFrame;                      // animation frame
    u8 unk5E[2];
    UnkBytes8 dir;                      // facing (copied from the zako's dir)
    s16 unk68;
    u8 unk6A[6];
} UnkD80144690;

extern void Zako_SetTypeModel_80052058(UnkD80144690 *, s32);
extern void Zako_GetAnimTable_800520C8(UnkD80144690 *, s32);

void ZakoAI_Type42_InitPart_8013F4B0(Zako *z, UnkD80144690 *part, s32 model) {
    Zako_SetTypeModel_80052058(part, model);
    Zako_GetAnimTable_800520C8(part, model);
    part->animFrame = 0;
    *(s16 *)&part->dir.b[6] = 3;
    part->dir = *(UnkBytes8 *)&z->dir;
    part->posX = z->posX;
    part->posY = z->posY;
    part->posZ = z->posZ;
}
