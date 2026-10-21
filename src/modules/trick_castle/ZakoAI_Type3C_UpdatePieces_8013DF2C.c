#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entity {
    u8 pad0[0x14];
    s32 boneMats;                       // 0x14 per-bone matrices
    u8 pad18[4];
    u8 rootTrans[8];                    // 0x1C root-bone translation (Model_PoseBones_800157A0 writes it from bone 1's pose matrix); used as the dust / effect position
    s32 posX;                           // 0x24 posX
    s32 posY;                           // 0x28 posY
    s32 posZ;                           // 0x2C posZ
    u8 pad30[0x30];
    u8 dir[0x10];                       // 0x60 facing (Matrix_FromDirXZ input)
    s16 velX;                           // velocity x
    s16 velY;                           // velocity y, +4 per frame
    s16 velZ;                           // velocity z
    s16 bounces;                        // ground hits; 2 = stopped and not drawn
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
extern void ZakoAI_Type3C_PieceEffect_8013DD40(void *);
void ZakoAI_Type3C_UpdatePieces_8013DF2C(Zako *obj) {
    SVECTOR pos;
    Entity *e;
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_80144F38_type3CPieces[i].bounces != 2) {
            D_80144F38_type3CPieces[i].posX = D_80144F38_type3CPieces[i].posX + D_80144F38_type3CPieces[i].velX;
            D_80144F38_type3CPieces[i].posY = D_80144F38_type3CPieces[i].posY + D_80144F38_type3CPieces[i].velY;
            D_80144F38_type3CPieces[i].posZ = D_80144F38_type3CPieces[i].posZ + D_80144F38_type3CPieces[i].velZ;
            D_80144F38_type3CPieces[i].velY = D_80144F38_type3CPieces[i].velY + 4;
            e = &D_80144F38_type3CPieces[i];

            if (obj->posY < D_80144F38_type3CPieces[i].posY) {
                D_80144F38_type3CPieces[i].posY = obj->posY;
                D_80144F38_type3CPieces[i].bounces++;
                ZakoAI_Type3C_PieceDust_8013DC04(e->rootTrans);

                if (i % 3 == 0) {
                    Obj_PlaySE_80055424(obj, 0x60);
                }

                D_80144F38_type3CPieces[i].velX = D_80144F38_type3CPieces[i].velX / 2;
                D_80144F38_type3CPieces[i].velY = D_80144F38_type3CPieces[i].velY / -3;
                D_80144F38_type3CPieces[i].velZ = D_80144F38_type3CPieces[i].velZ / 2;
                pos.vx = D_80144F38_type3CPieces[i].posX;
                pos.vy = D_80144F38_type3CPieces[i].posY;
                pos.vz = D_80144F38_type3CPieces[i].posZ;
            }

            if (Obj_IsOffscreen_80051430(&e->posX, 0, 0) == 0) {
                Matrix_FromDirXZ_80014824(e->dir, e->boneMats);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Block *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
                ZakoAI_Type3C_PieceEffect_8013DD40(e->rootTrans);
            }
        }
    }
}
