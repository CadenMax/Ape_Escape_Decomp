#include "ctx.h"

typedef struct Blk8 {
    u8 b[8];
} Blk8;

typedef struct Obj {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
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

extern void Zako_LoadModel_80052058(Obj *, void *);
extern void Zako_LoadAnims_800520C8(Obj *, void *);

void ZakoAI_Type26_BindShotModel_8013DF78(Obj *src, Obj *dst, void *modelId) {
    Zako_LoadModel_80052058(dst, modelId);
    Zako_LoadAnims_800520C8(dst, modelId);
    dst->unk5C = 0;
    dst->u60.h.d = 3;
    dst->u60.blk = src->u60.blk;
    dst->unk24 = src->unk24;
    dst->unk28 = src->unk28;
    dst->unk2C = src->unk2C;
}
