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

void ZakoAI_Type42_InitPart_8013F4B0(Zako *arg0, UnkD80144690 *arg1, s32 arg2) {
    Zako_LoadModel_80052058(arg1, arg2);
    Zako_LoadAnims_800520C8(arg1, arg2);
    arg1->unk5C = 0;
    *(s16 *)&arg1->unk60.b[6] = 3;
    arg1->unk60 = *(UnkBytes8 *)&arg0->dir;
    arg1->unk24 = arg0->posX;
    arg1->unk28 = arg0->posY;
    arg1->unk2C = arg0->posZ;
}
