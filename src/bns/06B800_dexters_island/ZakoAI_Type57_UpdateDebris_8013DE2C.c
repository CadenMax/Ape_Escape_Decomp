#include "ctx.h"
#include "game.h"

typedef struct Entity {
    u8 pad0[0x14];
    s32 boneMats;                       // 0x14 MATRIX * (rotated and scaled here)
    u8 pad18[0xC];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x40];
    s16 velX;                           // 0x70 velocity; UpdateDebris adds 7 to velY per frame
    s16 velY;                           // 0x72
    s16 velZ;                           // 0x74
    s16 spinX;                          // 0x76 added to rotX..Z per frame (mod 0x1000)
    s16 spinY;                          // 0x78
    s16 spinZ;                          // 0x7A
    s16 rotX;                           // 0x7C rotation angles (func_80030FC0)
    s16 rotY;                           // 0x7E
    s16 rotZ;                           // 0x80
    u8 owner;                           // 0x82 slot of the zako that burst
    u8 life;                            // 0x83 frames left; 0 = not drawn
    s16 floorY;                         // 0x84 y the piece bounces on (ScatterDebris: the zako's posY - 0x32)
    s16 scale;                          // 0x86 model scale
} Entity;

typedef struct Block {
    u8 data[0x4078];
} Block;

extern Game D_800EC410_game;
extern Entity D_80142CE0_type57Debris[20];
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void func_80030E80(s32, VECTOR *);
extern void Model_PoseBones_800157A0(Entity *, s32);
extern void Model_ProjectVerts_80016A80(Entity *);
extern void Model_DrawEnvOrLit_80016EDC(Block *, u8 *, Entity *);

void ZakoAI_Type57_UpdateDebris_8013DE2C(void) {
    VECTOR scale;
    SVECTOR pos;
    Entity *e;
    s32 i;
    s16 w;

    for (i = 0; i < 20; i++) {
        if (D_80142CE0_type57Debris[i].life != 0) {
            D_80142CE0_type57Debris[i].life--;
            D_80142CE0_type57Debris[i].posX = D_80142CE0_type57Debris[i].posX + D_80142CE0_type57Debris[i].velX;
            D_80142CE0_type57Debris[i].posY = D_80142CE0_type57Debris[i].posY + D_80142CE0_type57Debris[i].velY;
            D_80142CE0_type57Debris[i].posZ = D_80142CE0_type57Debris[i].posZ + D_80142CE0_type57Debris[i].velZ;
            D_80142CE0_type57Debris[i].velY = D_80142CE0_type57Debris[i].velY + 7;
            if (D_80142CE0_type57Debris[i].posY > D_80142CE0_type57Debris[i].floorY) {
                D_80142CE0_type57Debris[i].posY = D_80142CE0_type57Debris[i].floorY;
                D_80142CE0_type57Debris[i].velY = -(D_80142CE0_type57Debris[i].velY / 2);
                pos.vx = D_80142CE0_type57Debris[i].posX;
                pos.vy = D_80142CE0_type57Debris[i].posY;
                pos.vz = D_80142CE0_type57Debris[i].posZ;
            }
            D_80142CE0_type57Debris[i].rotX = (D_80142CE0_type57Debris[i].rotX + D_80142CE0_type57Debris[i].spinX) % 4096;
            D_80142CE0_type57Debris[i].rotY = (D_80142CE0_type57Debris[i].rotY + D_80142CE0_type57Debris[i].spinY) % 4096;
            D_80142CE0_type57Debris[i].rotZ = (D_80142CE0_type57Debris[i].rotZ + D_80142CE0_type57Debris[i].spinZ) % 4096;
            e = &D_80142CE0_type57Debris[i];
            if (Obj_IsOffscreen_80051430(&e->posX, 0, 0) == 0) {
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
