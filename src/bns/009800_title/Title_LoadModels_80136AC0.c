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
    u32 *unk18;
    u8 pad1C[0x40];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xA];
    s16 unk70;
    s16 unk72;
    u32 *unk74;
    u8 pad78[0x10];
} ObjA;

typedef struct ObjB {
    u8 pad0[0x10];
} ObjB;

typedef struct ObjC {
    u8 pad0[0x1C];
    s32 unk1C;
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
        o->unk18 = p + *p + 1;
        o->unk74 = (u32 *)h + (&h->e[i])[1].ofs + 1;
        o->unk5C = 0;
        o->unk5E = 0;
        o->unk70 = 0;
        o->unk72 = 0;
        o->unk60 = 0;
        o->unk62 = 0;
        o->unk64 = -0x1000;
    }
    for (i = 4; i < 6; i++) {
        Model_BindRigid_80015D30(&D_80137980_groundModel[i], (u32 *)h + h->e[i].ofs);
    }
    for (i = 6; i < 7; i++) {
        RoomModel_Bind_80015C54(&D_801378C0[i], (u32 *)h + h->e[i].ofs);
        ((ObjC *)(((i - 6) << 5) + (u32)&D_801378C0[6]))->unk1C = 0;
    }
}
