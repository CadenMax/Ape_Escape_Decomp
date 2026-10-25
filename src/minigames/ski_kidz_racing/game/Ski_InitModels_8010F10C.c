#include "ctx.h"

typedef struct E8 {
    s16 pad;
    s16 x;
    s16 y;
    s16 z;
} E8;

typedef struct V4 {
    s32 pad;
    s32 x;
    s32 y;
    s32 z;
} V4;

extern E8 *D_8016F7B0_modelBones[6];
// A racer model (Ski_DrawModel_8010F374): the vertex and face counts, the vertices, then the faces.
typedef struct SkiModel {
    s16 nverts;
    s16 nfaces;
    SVECTOR verts[1];
} SkiModel;

extern SkiModel *D_8016F798_modelHeaders[6];
extern s32 D_80173A88_modelBoneOrigins[6][32];
extern s32 *D_801403C0_models;
extern u16 D_80138658_modelBoneLists[];

void Ski_InitModels_8010F10C(void) {
    s16 i;
    s16 j;
    s16 cnt;
    s16 k;
    u16 v;
    u16 *p;

    for (i = 0; i < 6; i++) {
        p = (u16 *)&D_801403C0_models[D_801403C0_models[i] / 4];
        D_8016F7B0_modelBones[i] = (E8 *)(p + 2);
        D_8016F798_modelHeaders[i] = (SkiModel *)(p + *(s16 *)p);
        D_80173A88_modelBoneOrigins[i][1] = D_8016F7B0_modelBones[i][0].x << 10;
        D_80173A88_modelBoneOrigins[i][2] = D_8016F7B0_modelBones[i][0].y << 10;
        D_80173A88_modelBoneOrigins[i][3] = D_8016F7B0_modelBones[i][0].z << 10;
        p = D_80138658_modelBoneLists;

        for (j = 0; j < 8; j++) {
            cnt = *p++;
            while (cnt > 0) {
                v = *p++;
                k = v & 0x7FFF;

                if (v & 0x8000) {
                    // do/while (0): extra loop depth reorders register allocation and code placement here; needed for the byte match
                    do {
                        D_80173A88_modelBoneOrigins[i][k * 4 + 1] = D_8016F7B0_modelBones[i][k].x << 10;
                    } while (0);

                    D_80173A88_modelBoneOrigins[i][k * 4 + 2] = D_8016F7B0_modelBones[i][k].y << 10;
                    D_80173A88_modelBoneOrigins[i][k * 4 + 3] = D_8016F7B0_modelBones[i][k].z << 10;
                } else {
                    D_80173A88_modelBoneOrigins[i][k * 4 + 1] = (D_8016F7B0_modelBones[i][k].x - D_8016F7B0_modelBones[i][j].x) << 10;
                    D_80173A88_modelBoneOrigins[i][k * 4 + 2] = (D_8016F7B0_modelBones[i][k].y - D_8016F7B0_modelBones[i][j].y) << 10;
                    D_80173A88_modelBoneOrigins[i][k * 4 + 3] = (D_8016F7B0_modelBones[i][k].z - D_8016F7B0_modelBones[i][j].z) << 10;
                }

                cnt--;
            }
        }
    }
}
