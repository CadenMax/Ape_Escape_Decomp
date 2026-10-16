#include "ctx.h"
#include "room53boss.h"
#include "game.h"

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} Header;

typedef struct Elem {
    s32 pad[6];
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count at +0, the {start, end} table from +4)
} Elem;

extern Game D_800EC410_game;
extern u8 *D_80140870_partModels[];
extern u16 *D_80140898_partAnims[];
extern void Model_BindAuto_80015BC0(Room53BossPart *, void *);

void SpecterLand_Room53Boss_BindPartModel_8013D10C(s32 idx, Room53BossPart *mdl, void **outAnim) {
    Header *h;
    Elem *e;
    u16 *p;
    u8 *q;
    u8 *base;

    h = D_800EC410_game.zakoData;
    base = (u8 *)h + h->spawnsOfs;
    D_80140870_partModels[idx] = (u8 *)h + ((Elem *)(base + (idx * 0x20)))->modelOfs;
    e = (Elem *)(base + (idx * 0x20));
    D_80140898_partAnims[idx] = p = (u16 *)((u8 *)D_800EC410_game.zakoData + e->animOfs);
    q = (u8 *)p + 4;
    *outAnim = q;
    mdl->animData = q + (*p * 4);
    Model_BindAuto_80015BC0(mdl, D_80140870_partModels[idx]);
}
