#include "ctx.h"
#include "game.h"

typedef struct Entity {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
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
    u8 unk82;
    u8 unk83;
    s16 unk84;
    s16 unk86;
} Entity;

typedef struct Block {
    u8 data[0x4078];
} Block;

extern Game D_800EC410_game;
extern Entity D_80141950_type40Debris[16];
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void func_80030E80(s32, VECTOR *);
extern void Model_PoseBones_800157A0(Entity *, s32);
extern void Model_ProjectVerts_80016A80(Entity *);
extern void Model_DrawEnvOrLit_80016EDC(Block *, u8 *, Entity *);

void ZakoAI_Type40_UpdateDebris_8013DB40(void) {
    VECTOR scale;
    SVECTOR pos;
    Entity *e;
    s32 i;
    s16 w;

    for (i = 0; i < 16; i++) {
        if (D_80141950_type40Debris[i].unk83 != 0) {
            D_80141950_type40Debris[i].unk83--;
            D_80141950_type40Debris[i].unk24 = D_80141950_type40Debris[i].unk24 + D_80141950_type40Debris[i].unk70;
            D_80141950_type40Debris[i].unk28 = D_80141950_type40Debris[i].unk28 + D_80141950_type40Debris[i].unk72;
            D_80141950_type40Debris[i].unk2C = D_80141950_type40Debris[i].unk2C + D_80141950_type40Debris[i].unk74;
            D_80141950_type40Debris[i].unk72 = D_80141950_type40Debris[i].unk72 + 7;
            if (D_80141950_type40Debris[i].unk28 > D_80141950_type40Debris[i].unk86) {
                D_80141950_type40Debris[i].unk28 = D_80141950_type40Debris[i].unk86;
                D_80141950_type40Debris[i].unk72 = -(D_80141950_type40Debris[i].unk72 / 2);
                pos.vx = D_80141950_type40Debris[i].unk24;
                pos.vy = D_80141950_type40Debris[i].unk28;
                pos.vz = D_80141950_type40Debris[i].unk2C;
            }
            D_80141950_type40Debris[i].unk7C = (D_80141950_type40Debris[i].unk7C + D_80141950_type40Debris[i].unk76) % 4096;
            D_80141950_type40Debris[i].unk7E = (D_80141950_type40Debris[i].unk7E + D_80141950_type40Debris[i].unk78) % 4096;
            D_80141950_type40Debris[i].unk80 = (D_80141950_type40Debris[i].unk80 + D_80141950_type40Debris[i].unk7A) % 4096;
            e = &D_80141950_type40Debris[i];
            if (Obj_IsOffscreen_80051430(&e->unk24, 0, 0) == 0) {
                func_80030FC0(&e->unk7C, e->unk14);
                w = e->unk84;
                scale.vz = w;
                scale.vy = w;
                scale.vx = w;
                func_80030E80(e->unk14, &scale);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Block *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
            }
        }
    }
}
