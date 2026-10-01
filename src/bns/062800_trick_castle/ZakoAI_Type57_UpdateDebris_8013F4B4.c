#include "ctx.h"
#include "zakoshots.h"
#include "game.h"

typedef struct Big {
    u8 pad[0x4078];
} Big;

extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];
extern ZakoType57Debris D_80145280_type57Debris[20];

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(ZakoType57Debris *, s32);
extern void Model_ProjectVerts_80016A80(ZakoType57Debris *);
extern void Model_DrawEnvOrLit_80016EDC(Big *, u8 *, ZakoType57Debris *);

void ZakoAI_Type57_UpdateDebris_8013F4B4(void) {
    s32 scale[3];
    ZakoType57Debris *base;
    ZakoType57Debris *e;
    s32 i;
    s32 t;

    base = D_80145280_type57Debris;
    for (i = 0; i < 20; i++) {
        e = &base[i];
        if (e->life != 0) {
            e->life--;
            e->posX += e->velX;
            e->posY += e->velY;
            e->posZ += e->velZ;
            e->velY += 7;
            e->rotX = (e->rotX + e->spinX) % 4096;
            e->rotY = (e->rotY + e->spinY) % 4096;
            e->rotZ = (e->rotZ + e->spinZ) % 4096;
            if (Obj_IsOffscreen_80051430(&e->posX, 0, 0) == 0) {
                func_80030FC0(&e->rotX, e->boneMats);
                t = e->scale;
                scale[2] = t;
                scale[1] = t;
                scale[0] = t;
                func_80030E80(e->boneMats, scale);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Big *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
            }
        }
    }
}
