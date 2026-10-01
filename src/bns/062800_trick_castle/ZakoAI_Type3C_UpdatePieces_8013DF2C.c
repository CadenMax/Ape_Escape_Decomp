#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entity {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[4];
    u8 unk1C[8];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    u8 unk60[0x10];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
} Entity;

typedef struct Block {
    u8 data[0x4078];
} Block;

extern Game D_800EC410_game;
extern Entity D_80144F38_type3CPieces[7];
extern u8 D_800E7DC0_projVerts[];

extern void ZakoAI_Type3C_PieceDust_8013DC04(void *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Entity *, s32);
extern void Model_ProjectVerts_80016A80(Entity *);
extern void Model_DrawEnvOrLit_80016EDC(Block *, u8 *, Entity *);
extern void ZakoAI_Type3C_PieceFX_8013DD40(void *);
void ZakoAI_Type3C_UpdatePieces_8013DF2C(Zako *obj) {
    SVECTOR pos;
    Entity *e;
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_80144F38_type3CPieces[i].unk76 != 2) {
            D_80144F38_type3CPieces[i].unk24 = D_80144F38_type3CPieces[i].unk24 + D_80144F38_type3CPieces[i].unk70;
            D_80144F38_type3CPieces[i].unk28 = D_80144F38_type3CPieces[i].unk28 + D_80144F38_type3CPieces[i].unk72;
            D_80144F38_type3CPieces[i].unk2C = D_80144F38_type3CPieces[i].unk2C + D_80144F38_type3CPieces[i].unk74;
            D_80144F38_type3CPieces[i].unk72 = D_80144F38_type3CPieces[i].unk72 + 4;
            e = &D_80144F38_type3CPieces[i];
            if (obj->posY < D_80144F38_type3CPieces[i].unk28) {
                D_80144F38_type3CPieces[i].unk28 = obj->posY;
                D_80144F38_type3CPieces[i].unk76++;
                ZakoAI_Type3C_PieceDust_8013DC04(e->unk1C);
                if (i % 3 == 0) {
                    Obj_PlaySE_80055424(obj, 0x60);
                }
                D_80144F38_type3CPieces[i].unk70 = D_80144F38_type3CPieces[i].unk70 / 2;
                D_80144F38_type3CPieces[i].unk72 = D_80144F38_type3CPieces[i].unk72 / -3;
                D_80144F38_type3CPieces[i].unk74 = D_80144F38_type3CPieces[i].unk74 / 2;
                pos.vx = D_80144F38_type3CPieces[i].unk24;
                pos.vy = D_80144F38_type3CPieces[i].unk28;
                pos.vz = D_80144F38_type3CPieces[i].unk2C;
            }
            if (Obj_IsOffscreen_80051430(&e->unk24, 0, 0) == 0) {
                Matrix_FromDirXZ_80014824(e->unk60, e->unk14);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Block *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
                ZakoAI_Type3C_PieceFX_8013DD40(e->unk1C);
            }
        }
    }
}
