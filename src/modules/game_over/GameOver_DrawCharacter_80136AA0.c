#include "ctx.h"
#include "game.h"

typedef struct AnimKey {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} AnimKey;

typedef struct UnkA {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 boneMats;                       // MATRIX * per bone
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    s32 unk30[11];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation
    s32 dir[4];                         // facing direction (dirX/Y/Z as s16 in the other copies)
    s16 loopAnim;                       // animation started when the current one passes its end; < 0 holds the last frame
    s16 unk72;
    AnimKey *anims;                     // {start, end} per animation
} UnkA;

typedef struct UnkB {
    s32 pad[21];
    u32 startDelay;                     // frames before the character animates and draws (variant +4: 0xB4 / 0xE6)
    u32 unk58;
    u32 frame;                          // frames since the screen started
} UnkB;

typedef struct UnkD {
    s32 unk0;
    s32 unk4;
} UnkD;

extern UnkA D_80136F88_character;
extern UnkB D_80137010_camera;
extern s32 D_80137060_variantCharacterY;
extern u8 D_800E7DC0_projVerts;
extern Game D_800EC410_game;

extern void VectorNormalSS(s32 *, UnkD *);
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

    if (D_80137010_camera.frame >= D_80137010_camera.startDelay) {
        p->animFrame = p->animFrame + 1;
        if (p->anims[p->anim].end < (s32) p->animFrame) {
            if (p->loopAnim < 0) {
                p->animFrame = p->animFrame - 1;
                flag = 1;
            } else {
                p->animFrame = p->anims[p->loopAnim].start;
                p->anim = p->loopAnim;
            }
        }

        VectorNormalSS(p->dir, &dir);
        Matrix_FromDirXZ_80014824(&dir, p->boneMats);

        if (flag != 0) {
            p->posX = Math_StepToward_800463C4(p->posX, 0x13C, 0x10);
            p->posZ = -0x12C;
        } else {
            p->posX = 0x40;
            p->posZ = -0x12C;
            p->posY = (p->posY + D_80137060_variantCharacterY + 0x30) >> 1;
        }

        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
    }
}
