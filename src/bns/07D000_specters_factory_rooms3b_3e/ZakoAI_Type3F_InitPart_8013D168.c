#include "ctx.h"
#include "zako.h"

typedef struct Blob8 {
    char unk0[8];
} Blob8;

typedef union Blob8U {
    Blob8 blob;
    struct {
        char pad[6];
        s16 unk6;
    } f;
} Blob8U;

typedef struct Thing {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x5C - 0x30];
    s16 unk5C;
    s16 unk5E;
    Blob8U unk60;
} Thing;

extern void Zako_LoadModel_80052058(Thing *, void *);
extern void Zako_LoadAnims_800520C8(Thing *, void *);

void ZakoAI_Type3F_InitPart_8013D168(Zako *src, Thing *dst, void *model) {
    Zako_LoadModel_80052058(dst, model);
    Zako_LoadAnims_800520C8(dst, model);
    dst->unk5C = 0;
    dst->unk60.f.unk6 = 3;
    dst->unk60.blob = *(Blob8 *)&src->dir;
    dst->unk24 = src->posX;
    dst->unk28 = src->posY;
    dst->unk2C = src->posZ;
}
