#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Particle {
    u8 pad00[0x14]; // 0x00
    void *boneMats;                     // the matrix rotated by rotX..Z (RotMatrixYXZ)
    u8 pad18[0xC]; // 0x18
    s32 x;                              // position (named x/y/z in BurstDebris's copy, Deb)
    s32 y;                              // position y
    s32 z;                              // position z
    u8 pad30[0x40]; // 0x30
    s16 velX;                           // added to x each frame
    s16 velY;                           // added to y; +7 per frame, halved and negated on hitting the floor
    s16 velZ;                           // added to z each frame
    s16 spinX;                          // added to rotX each frame (mod 4096)
    s16 spinY;                          // added to rotY each frame
    s16 spinZ;                          // added to rotZ each frame
    s16 rotX;                           // rotation angles (&rotX is the SVECTOR for RotMatrixYXZ)
    s16 rotY;                           // rotY
    s16 rotZ;                           // rotZ
    u8 owner;                           // the bursting walker's zako slot (its homeY/posY are the floor)
    u8 life;                            // frames left: 0x3C at the burst, -1 per frame; 0 = inactive
} Particle;

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

extern Game D_800EC410_game;
extern Particle D_80140BC8_type07Debris[16];
extern Zako D_800E6A20_zako[];
extern u8 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void RotMatrixYXZ(void *, void *);
extern void Model_PoseBones_800157A0(Particle *, s32);
extern void Model_ProjectVerts_80016A80(Particle *);
extern void Model_DrawEnvOrLit_80016EDC(BigElem *, u8 *, Particle *);

void ZakoAI_Type07_UpdateDebris_8013D488(void) {
    SVECTOR pos;
    Particle *base;
    Particle *p;
    Zako *z;
    s32 i;

    base = D_80140BC8_type07Debris;

    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->life == 0) {
            continue;
        }

        p->life--;
        p->x += p->velX;
        p->y += p->velY;
        p->z += p->velZ;
        p->velY += 7;
        z = &D_800E6A20_zako[p->owner];
        if (z->homeY < p->y) {
            // volatile: re-reads velY after the +7 store instead of reusing the register; needed for the byte match
            {
                s16 v = -(*(volatile s16 *)&p->velY / 2);
                s32 w = z->posY;
                s16 x = p->x;
                p->velY = v;
                p->y = w;
                pos.vx = x;
            }

            pos.vy = p->y;
            pos.vz = p->z;
        }

        p->rotX = (p->rotX + p->spinX) % 4096;
        p->rotY = (p->rotY + p->spinY) % 4096;
        p->rotZ = (p->rotZ + p->spinZ) % 4096;

        if (Obj_IsOffscreen_80051430(&p->x, 0, 0) == 0) {
            RotMatrixYXZ(&p->rotX, p->boneMats);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC((BigElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
        }
    }
}
