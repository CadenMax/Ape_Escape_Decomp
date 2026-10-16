#include "ctx.h"
#include "game.h"

typedef struct AnimHdr {
    s8 pad0[8]; // 0x00
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} AnimHdr;

typedef struct AnimEntry {
    s8 pad0[0x18]; // 0x00
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count at +0, the {start, end} table from +4)
} AnimEntry;

typedef struct AnimTarget {
    s8 pad0[0x18]; // 0x00
    u32 *animData;                      // object header animData (player.h 0x18): the data after the anim table
} AnimTarget;

extern Game D_800EC410_game;
extern void *D_80144410_partModels[];
extern u16 *D_80144438_partAnims[];

extern void Model_BindAuto_80015BC0(AnimTarget *, void *);

void SpecterLand_Room56Boss_BindPartModel_8013D000(s32 idx, AnimTarget *mdl, u32 **outAnim) {
    AnimEntry *tbl;
    u16 **dst;
    u16 *p;
    u32 *q;

    tbl = (AnimEntry *)((u8 *)D_800EC410_game.zakoData + ((AnimHdr *)D_800EC410_game.zakoData)->spawnsOfs);
    D_80144410_partModels[idx] = (void *)((u8 *)D_800EC410_game.zakoData + tbl[idx].modelOfs);
    dst = &D_80144438_partAnims[idx];
    p = (u16 *)((u8 *)D_800EC410_game.zakoData + tbl[idx].animOfs);
    q = (u32 *)(p + 2);
    *dst = p;
    *outAnim = q;
    mdl->animData = q + *p;
    Model_BindAuto_80015BC0(mdl, D_80144410_partModels[idx]);
}
