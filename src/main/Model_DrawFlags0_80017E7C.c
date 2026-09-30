#include "ctx.h"

typedef struct {
    u8 pad[0xE];
    u16 count;
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    u32 *colors;
    s32 unk8;
} Model;

typedef struct {
    u8 pad0[0x3C4];
    u16 unk3C4;
    u16 unk3C6;
    u8 pad1[0x2C];
    u8 unk3F4;
} Scratch;

extern void Model_EmitPrims_800180D8(void *arg0, s32 arg1, MATRIX *arg2);

// Like RoomModel_Draw's non-animated path: lights header +0xE vertex colours into the scratchpad with emit mode 0, then Model_EmitPrims. Callers: Effect_UpdateDebris, bns.0B0000.
void Model_DrawFlags0_80017E7C(void *ot, MATRIX *mtx, Model *model) {
    Scratch *scr;
    u32 *src;
    u32 *dst;
    s32 i;
    s32 n;
    s32 prims;

    prims = model->unk8;
    scr = (Scratch *)0x1F800000;
    scr->unk3F4 = 0;
    scr->unk3C6 = 0;
    scr->unk3C4 = 0;

    n = model->hdr->count;
    src = model->colors;
    dst = (u32 *)0x1F800000;
    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }
    Model_EmitPrims_800180D8(ot, prims, mtx);
}
