#include "ctx.h"
#include "game.h"

typedef struct Entity {
    u8 unk00[0x14];
    s32 boneMats;                       // 0x14 MATRIX *
    u8 unk18[0xC];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 unk30[0x40];
    s16 velX;                           // 0x70 velocity; UpdateDebris adds 7 to velY per frame
    s16 velY;                           // 0x72
    s16 velZ;                           // 0x74
    s16 spinX;                          // 0x76 added to rotX..Z per frame (mod 0x1000)
    s16 spinY;                          // 0x78
    s16 spinZ;                          // 0x7A
    s16 rotX;                           // 0x7C rotation angles (RotMatrixYXZ)
    s16 rotY;                           // 0x7E
    s16 rotZ;                           // 0x80
    u8 owner;                           // 0x82 slot of the zako that burst
    u8 life;                            // 0x83 frames left (0x3C); 0 = not drawn
} Entity;

extern Entity D_801438B0_type71Debris[16];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void RotMatrixYXZ(void *, s32);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type71_UpdateDebris_8013FAB8(void) {
    s32 i;
    Entity *base;
    Entity *p;

    base = D_801438B0_type71Debris;

    for (i = 0; i < 16; i++) {
        p = base + i;
        if (p->life != 0) {
            p->life--;
            p->posX += p->velX;
            p->posY += p->velY;
            p->posZ += p->velZ;
            p->velY += 7;

            if (p->posY >= -0xA00) {
                p->posY = -0xA00;
                p->velY = -(p->velY / 2);
            }

            p->rotX = (p->rotX + p->spinX) % 0x1000;
            p->rotY = (p->rotY + p->spinY) % 0x1000;
            p->rotZ = (p->rotZ + p->spinZ) % 0x1000;

            if (Obj_IsOffscreen_80051430(&p->posX, 0, 0) == 0) {
                RotMatrixYXZ(&p->rotX, p->boneMats);
                Model_PoseBones_800157A0(p, 3);
                Model_ProjectVerts_80016A80(p);
                Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            }
        }
    }
}
