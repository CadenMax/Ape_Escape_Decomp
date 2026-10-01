#include "ctx.h"
#include "specterride.h"
#include "game.h"

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

extern Game D_800EC410_game;
extern ZakoDebris D_80142C40_type60Debris[16];
extern u8 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void func_80030FC0(void *, void *);
extern void func_80030E80(void *, VECTOR *);
extern void Model_PoseBones_800157A0(ZakoDebris *, s32);
extern void Model_ProjectVerts_80016A80(ZakoDebris *);
extern void Model_DrawEnvOrLit_80016EDC(BigElem *, u8 *, ZakoDebris *);

void ZakoAI_Type60_UpdateDebris_8013F618(void) {
    VECTOR scale;
    SVECTOR pos;
    ZakoDebris *base;
    ZakoDebris *p;
    s32 i;
    s16 s;

    base = D_80142C40_type60Debris;
    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->life == 0) {
            continue;
        }
        p->life--;
        p->posX += p->velX;
        p->posY += p->velY;
        p->posZ += p->velZ;
        p->velY += 7;
        if (p->floorY < p->posY) {
            p->posY = p->floorY;
            p->velY = -(p->velY / 2);
            pos.vx = p->posX;
            pos.vy = p->posY;
            pos.vz = p->posZ;
        }
        p->rotX = (p->rotX + p->spinX) % 4096;
        p->rotY = (p->rotY + p->spinY) % 4096;
        p->rotZ = (p->rotZ + p->spinZ) % 4096;
        if (Obj_IsOffscreen_80051430(&p->posX, 0, 0) == 0) {
            func_80030FC0(&p->rotX, p->boneMats);
            s = p->scale;
            scale.vz = s;
            scale.vy = s;
            scale.vx = s;
            func_80030E80(p->boneMats, &scale);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC((BigElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
        }
    }
}
