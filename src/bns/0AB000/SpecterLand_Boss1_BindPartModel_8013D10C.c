#include "ctx.h"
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

typedef struct Obj {
    u8 pad[0x18];
    void *unk18;
} Obj;

extern Game D_800EC410_game;
extern u8 *D_80140870_partModels[];
extern u16 *D_80140898_partAnims[];
extern void Model_BindAuto_80015BC0(Obj *, void *);

void SpecterLand_Boss1_BindPartModel_8013D10C(s32 arg0, Obj *arg1, void **arg2) {
    Header *h;
    Elem *e;
    u16 *p;
    u8 *q;
    u8 *base;

    h = D_800EC410_game.zakoData;
    base = (u8 *)h + h->unk8;
    D_80140870_partModels[arg0] = (u8 *)h + ((Elem *)(base + (arg0 * 0x20)))->unk18;
    e = (Elem *)(base + (arg0 * 0x20));
    D_80140898_partAnims[arg0] = p = (u16 *)((u8 *)D_800EC410_game.zakoData + e->unk1C);
    q = (u8 *)p + 4;
    *arg2 = q;
    arg1->unk18 = q + (*p * 4);
    Model_BindAuto_80015BC0(arg1, D_80140870_partModels[arg0]);
}
