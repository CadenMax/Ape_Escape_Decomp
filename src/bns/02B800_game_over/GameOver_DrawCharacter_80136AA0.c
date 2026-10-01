#include "ctx.h"
#include "game.h"

typedef struct AnimKey {
    u16 unk0;
    s16 unk2;
} AnimKey;

typedef struct UnkA {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30[11];
    u16 unk5C;
    u16 unk5E;
    s32 unk60[4];
    s16 unk70;
    s16 unk72;
    AnimKey *unk74;
} UnkA;

typedef struct UnkB {
    s32 pad[21];
    u32 unk54;
    u32 unk58;
    u32 unk5C;
} UnkB;

typedef struct UnkD {
    s32 unk0;
    s32 unk4;
} UnkD;

extern UnkA D_80136F88_character;
extern UnkB D_80137010_camera;
extern s32 D_80137060;
extern u8 D_800E7DC0_projVerts;
extern Game D_800EC410_game;

extern void func_80030200(s32 *, UnkD *);
extern void Matrix_FromDirXZ_80014824(UnkD *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void Model_PoseBones_800157A0(UnkA *, s32);
extern void Model_ProjectVerts_80016A80(UnkA *);
extern void Model_Draw_80017CF4(void *, void *, UnkA *);

void GameOver_DrawCharacter_80136AA0(void) {
    UnkD dir;
    s32 flag;
    UnkA *p;

    flag = 0;
    p = &D_80136F88_character;
    if (D_80137010_camera.unk5C >= D_80137010_camera.unk54) {
        p->unk5C = p->unk5C + 1;
        if (p->unk74[p->unk5E].unk2 < (s32) p->unk5C) {
            if (p->unk70 < 0) {
                p->unk5C = p->unk5C - 1;
                flag = 1;
            } else {
                p->unk5C = p->unk74[p->unk70].unk0;
                p->unk5E = p->unk70;
            }
        }
        func_80030200(p->unk60, &dir);
        Matrix_FromDirXZ_80014824(&dir, p->unk14);
        if (flag != 0) {
            p->unk24 = Math_StepToward_800463C4(p->unk24, 0x13C, 0x10);
            p->unk2C = -0x12C;
        } else {
            p->unk24 = 0x40;
            p->unk2C = -0x12C;
            p->unk28 = (p->unk28 + D_80137060 + 0x30) >> 1;
        }
        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
    }
}
