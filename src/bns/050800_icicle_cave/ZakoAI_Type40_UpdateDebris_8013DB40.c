#include "ctx.h"
#include "game.h"

typedef struct Entity {
    u8 pad0[0x14];
    s32 boneMats;                       // 0x14 MATRIX * per bone
    u8 pad18[0xC];
    s32 x;                              // position x
    s32 y;                              // position y
    s32 z;                              // position z
    u8 pad30[0x40];
    s16 velX;                           // added to x each frame
    s16 velY;                           // added to y; +7 per frame, halved and negated on hitting the floor
    s16 velZ;                           // added to z each frame
    s16 spinX;                          // added to rotX each frame (mod 4096)
    s16 spinY;                          // added to rotY each frame
    s16 spinZ;                          // added to rotZ each frame
    s16 rotX;                           // rotation angles (&rotX is the SVECTOR for func_80030FC0)
    s16 rotY;                           // rotY
    s16 rotZ;                           // rotZ
    u8 owner;                           // the bursting zako's slot (Zako.slot); no reader found
    u8 life;                            // frames left: 0x1E at the burst, -1 per frame; 0 = inactive
    s16 scale;                          // uniform ScaleMatrix factor (0x1000 = 1.0): 0x1000/(i%3+4)
    s16 floorY;                         // y the piece bounces on: the bursting zako's posY - 0x32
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
        if (D_80141950_type40Debris[i].life != 0) {
            D_80141950_type40Debris[i].life--;
            D_80141950_type40Debris[i].x = D_80141950_type40Debris[i].x + D_80141950_type40Debris[i].velX;
            D_80141950_type40Debris[i].y = D_80141950_type40Debris[i].y + D_80141950_type40Debris[i].velY;
            D_80141950_type40Debris[i].z = D_80141950_type40Debris[i].z + D_80141950_type40Debris[i].velZ;
            D_80141950_type40Debris[i].velY = D_80141950_type40Debris[i].velY + 7;
            if (D_80141950_type40Debris[i].y > D_80141950_type40Debris[i].floorY) {
                D_80141950_type40Debris[i].y = D_80141950_type40Debris[i].floorY;
                D_80141950_type40Debris[i].velY = -(D_80141950_type40Debris[i].velY / 2);
                pos.vx = D_80141950_type40Debris[i].x;
                pos.vy = D_80141950_type40Debris[i].y;
                pos.vz = D_80141950_type40Debris[i].z;
            }
            D_80141950_type40Debris[i].rotX = (D_80141950_type40Debris[i].rotX + D_80141950_type40Debris[i].spinX) % 4096;
            D_80141950_type40Debris[i].rotY = (D_80141950_type40Debris[i].rotY + D_80141950_type40Debris[i].spinY) % 4096;
            D_80141950_type40Debris[i].rotZ = (D_80141950_type40Debris[i].rotZ + D_80141950_type40Debris[i].spinZ) % 4096;
            e = &D_80141950_type40Debris[i];
            if (Obj_IsOffscreen_80051430(&e->x, 0, 0) == 0) {
                func_80030FC0(&e->rotX, e->boneMats);
                w = e->scale;
                scale.vz = w;
                scale.vy = w;
                scale.vx = w;
                func_80030E80(e->boneMats, &scale);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                Model_DrawEnvOrLit_80016EDC((Block *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
            }
        }
    }
}
