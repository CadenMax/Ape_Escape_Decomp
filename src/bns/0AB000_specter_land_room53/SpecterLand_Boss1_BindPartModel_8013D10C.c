#include "ctx.h"
#include "specterboss1.h"
#include "game.h"

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Header;

typedef struct Elem {
    s32 pad[6];
    s32 unk18;
    s32 unk1C;
} Elem;

extern Game D_800EC410_game;
extern u8 *D_80140870_partModels[];
extern u16 *D_80140898_partAnims[];
extern void Model_BindAuto_80015BC0(Boss1Part *, void *);

void SpecterLand_Boss1_BindPartModel_8013D10C(s32 idx, Boss1Part *mdl, void **outAnim) {
    Header *h;
    Elem *e;
    u16 *p;
    u8 *q;
    u8 *base;

    h = D_800EC410_game.zakoData;
    base = (u8 *)h + h->unk8;
    D_80140870_partModels[idx] = (u8 *)h + ((Elem *)(base + (idx * 0x20)))->unk18;
    e = (Elem *)(base + (idx * 0x20));
    D_80140898_partAnims[idx] = p = (u16 *)((u8 *)D_800EC410_game.zakoData + e->unk1C);
    q = (u8 *)p + 4;
    *outAnim = q;
    mdl->animData = q + (*p * 4);
    Model_BindAuto_80015BC0(mdl, D_80140870_partModels[idx]);
}
