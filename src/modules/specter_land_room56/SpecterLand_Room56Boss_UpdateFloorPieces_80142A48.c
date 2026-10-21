#include "ctx.h"
#include "room56boss.h"

extern void *D_800EC418_gameOt;
extern u16 D_800AE9D0_rand1;
extern u8 D_80143F00_effectScripts[];
extern u8 D_80144068_impactRing[];
extern MATRIX D_800E7980_viewMatrix;
extern u8 D_800E7DC0_projVerts[];
extern Room56BossFloorPiece D_80145458_floorPieces[];

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnFrom_8006974C(s32, s16 *, void *, s32);
extern void Effect_SpawnRings_800702E4(s16 *, void *, s32, s32, s32);
extern void SpecterLand_Room56Boss_RumbleStrong_8013D9DC(void);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZYX(s16 *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(void *, MATRIX *, void *);
extern void Model_DrawFlags0_80017E7C(void *, void *, void *);

void SpecterLand_Room56Boss_UpdateFloorPieces_80142A48(void) {
    MATRIX m;
    Room56BossFloorPiece *p;
    s32 i;
    s32 j;
    u16 r;

    for (i = 0, p = D_80145458_floorPieces; i < 12; i++, p++) {
        if (p->active == 0) {
            continue;
        }

        p->pos[0] += p->vel[0];
        p->pos[1] += p->vel[1];
        p->pos[2] += p->vel[2];
        p->vel[1] += 8;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;

        if (((r >> 8) & 0x1F) == 0) {
            Sound_PlaySE_800878D0(0x60);
        }

        if (p->pos[1] >= -0x2DFF) {
            for (j = 0; j < 16; j++) {
                Effect_SpawnFrom_8006974C(0xCD, p->pos, D_80143F00_effectScripts, 0);
            }

            Effect_SpawnRings_800702E4(p->pos, D_80144068_impactRing, 1, 0, 0);
            Sound_PlaySE_800878D0(0xBA);
            SpecterLand_Room56Boss_RumbleStrong_8013D9DC();
            p->active = 0;
        } else {
            p->rot[0] += p->rotVel[0];
            p->rot[1] += p->rotVel[1];
            p->rot[2] += p->rotVel[2];
            Matrix_Identity_8004639C(&m);
            RotMatrixZYX(p->rot, &m);
            m.t[0] = p->pos[0];
            m.t[1] = p->pos[1];
            m.t[2] = p->pos[2];
            CompMatrix(&D_800E7980_viewMatrix, &m, &m);
            RoomModel_Project_8001610C(p->model, &m, D_800E7DC0_projVerts);
            Model_DrawFlags0_80017E7C(D_800EC418_gameOt, D_800E7DC0_projVerts, p->model);
        }
    }
}
