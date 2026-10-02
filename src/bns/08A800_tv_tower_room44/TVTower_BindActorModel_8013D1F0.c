#include "ctx.h"
#include "game.h"

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} Header;

typedef struct Elem {
    s32 pad[6];
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count, then the {start, end} table)
} Elem;

typedef struct Obj {
    u8 pad[0x18];
    void *animData;                     // object header animData (player.h 0x18): the data after the anim table
} Obj;

extern Game D_800EC410_game;
extern u8 *D_80143D50_actorModels[];
extern u16 *D_80143D60_actorAnims[];
extern void Model_BindAuto_80015BC0(Obj *, void *);

void TVTower_BindActorModel_8013D1F0(s32 idx, Obj *obj, void **animOut) {
    Header *h;
    Elem *e;
    u16 *p;
    u8 *q;
    u8 *base;

    h = D_800EC410_game.zakoData;
    base = (u8 *)h + h->spawnsOfs;
    D_80143D50_actorModels[idx] = (u8 *)h + ((Elem *)(base + (idx * 0x20)))->modelOfs;
    e = (Elem *)(base + (idx * 0x20));
    D_80143D60_actorAnims[idx] = p = (u16 *)((u8 *)D_800EC410_game.zakoData + e->animOfs);
    q = (u8 *)p + 4;
    *animOut = q;
    obj->animData = q + (*p * 4);
    Model_BindAuto_80015BC0(obj, D_80143D50_actorModels[idx]);
}
