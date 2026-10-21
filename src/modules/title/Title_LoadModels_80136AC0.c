#include "ctx.h"

typedef struct Ent {
    u16 ofs;
    u16 pad;
} Ent;

typedef struct Hdr {
    u32 id;
    Ent e[7];
} Hdr;

typedef struct ObjA {
    u8 pad0[0x18];
    u32 *animData;                      // animation data (the object header name, include/player.h:14)
    u8 pad1C[0x40];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation: index into animTable
    s16 dirX;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    s16 dirY;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    s16 dirZ;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    u8 pad66[0xA];
    s16 nextAnim;                       // animation switched to when the current one passes its end frame
    s16 unk72;
    u32 *animTable;                     // {start, end} frames per animation
    u8 pad78[0x10];
} ObjA;

typedef struct ObjB {
    u8 pad0[0x10];
} ObjB;

typedef struct ObjC {
    u8 pad0[0x1C];
    s32 rotOrMtx;                            // RoomModel.rotOrMtx (include/roommodel.h)
} ObjC;

extern ObjA D_80137870_actors[];
extern ObjB D_80137980_groundModel[];
extern ObjC D_801378C0[];

extern void Mem_Init_8008C0FC(void);
extern void Model_BindWide_80015B50(ObjA *, u32 *);
extern void Model_Bind_80015AE0(ObjA *, u32 *);
extern void Model_BindRigid_80015D30(ObjB *, u32 *);
extern void RoomModel_Bind_80015C54(ObjC *, u32 *);

// Sets up the title scene's models from the pack loaded at 0x80154000: two
// animated characters (D_80137870_actors) plus the extra models.
void Title_LoadModels_80136AC0(Hdr *h0) {
    Hdr *h = h0;
    ObjA *o;
    u32 *p;
    s32 i;

    Mem_Init_8008C0FC();

    for (i = 0; i < 4; i += 2) {
        o = &D_80137870_actors[i >> 1];

        if (i == 0) {
            Model_BindWide_80015B50(o, (u32 *)h + h->e[0].ofs);
        } else {
            Model_Bind_80015AE0(o, (u32 *)h + h->e[i].ofs);
        }

        p = (u32 *)((&h->e[i])[1].ofs * 4 + (s32)h);
        o->animData = p + *p + 1;
        o->animTable = (u32 *)h + (&h->e[i])[1].ofs + 1;
        o->animFrame = 0;
        o->anim = 0;
        o->nextAnim = 0;
        o->unk72 = 0;
        o->dirX = 0;
        o->dirY = 0;
        o->dirZ = -0x1000;
    }

    for (i = 4; i < 6; i++) { // groundModel[4..5] (0x10 each) are D_801379C0_attachModels[0..1]
        Model_BindRigid_80015D30(&D_80137980_groundModel[i], (u32 *)h + h->e[i].ofs);
    }

    for (i = 6; i < 7; i++) {
        RoomModel_Bind_80015C54(&D_801378C0[i], (u32 *)h + h->e[i].ofs);
        ((ObjC *)(((i - 6) << 5) + (u32)&D_801378C0[6]))->rotOrMtx = 0;
    }
}
