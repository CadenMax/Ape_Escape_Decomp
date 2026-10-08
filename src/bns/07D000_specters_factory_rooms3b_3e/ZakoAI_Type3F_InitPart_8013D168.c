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
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    char unk30[0x5C - 0x30];
    s16 animFrame;                      // 0x5C animation frame
    s16 unk5E;
    Blob8U dir;                         // 0x60 facing, copied from the zako's dir
} Thing;

extern void Zako_SetTypeModel_80052058(Thing *, void *);
extern void Zako_GetAnimTable_800520C8(Thing *, void *);

void ZakoAI_Type3F_InitPart_8013D168(Zako *src, Thing *dst, void *model) {
    Zako_SetTypeModel_80052058(dst, model);
    Zako_GetAnimTable_800520C8(dst, model);
    dst->animFrame = 0;
    dst->dir.f.unk6 = 3;
    dst->dir.blob = *(Blob8 *)&src->dir;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}
