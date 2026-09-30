#include "ctx.h"
#include "game.h"

typedef struct Entry {
    u8 pad00[0x14];
    s32 unk14;
    u8 pad18[0x0C];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x40];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82;
    u8 unk83;
    u8 pad84[2];
    s16 unk86;
} Entry;

typedef struct Big {
    u8 pad[0x4078];
} Big;

extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];
extern Entry D_80145280_type57Debris[20];

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Entry *, s32);
extern void Model_ProjectVerts_80016A80(Entry *);
extern void Model_DrawEnvOrLit_80016EDC(Big *, u8 *, Entry *);

void ZakoAI_Type57_UpdateDebris_8013F4B4(void) {
    s32 scale[3];
    Entry *base;
    Entry *e;
    s32 i;
    s32 t;

    base = D_80145280_type57Debris;
    for (i = 0; i < 20; i++) {
        e = &base[i];
        if (e->unk83 != 0) {
            e->unk83--;
            e->unk24 += e->unk70;
            e->unk28 += e->unk72;
            e->unk2C += e->unk74;
            e->unk72 += 7;
            e->unk7C = (e->unk7C + e->unk76) % 4096;
            e->unk7E = (e->unk7E + e->unk78) % 4096;
            e->unk80 = (e->unk80 + e->unk7A) % 4096;
            if (Obj_IsOffscreen_80051430(&e->unk24, 0, 0) == 0) {
                func_80030FC0(&e->unk7C, e->unk14);
                t = e->unk86;
                scale[2] = t;
                scale[1] = t;
                scale[0] = t;
                func_80030E80(e->unk14, scale);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Big *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
            }
        }
    }
}
