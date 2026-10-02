#include "ctx.h"
#include "textcursor.h"
#include "game.h"

typedef struct Pair {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} Pair;

typedef struct Model {
    u8 pad0[6];
    u16 vertCount;                      // model header vertex count
} Model;

typedef struct Item {
    Model *model;                       // model header
    u8 pad4[0x10];
    s32 boneMats;                       // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation (index into anims)
    s16 dirX;                           // facing direction
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end; -1 holds the last frame
    u16 flags;                          // bit 0 = active (updated and drawn), bit 1 = drawn half solid / half wireframe
    Pair *anims;                        // {start, end} per animation
    s16 dirToX;                         // facing lerp destination
    s16 dirToY;                         // facing lerp destination y
    s16 dirToZ;                         // facing lerp destination z
    s16 dirSteps;                       // frames left in the facing lerp
    s16 posToX;                         // position lerp destination
    s16 posToY;                         // position lerp destination y
    s16 posToZ;                         // position lerp destination z
    s16 posSteps;                       // frames left in the position lerp
} Item;

extern TextCursor D_8013B9D8_textCursor;
extern u8 D_8013B090_script[];
extern s32 D_800EA120_vertWork;
extern s32 D_800E9D40_boneMat1;
extern u8 *D_800B4E24_roomModels;
extern s32 func_8002FB70(s32);
extern void Briefing_ClampVertsY_80139F18(s32, s32, s32);
extern void Model_DrawWireframe_8001C938(void *, s32 *, Item *);
extern void Briefing_CopySplitRow_80139E44(s32);
extern void RoomModel_Project_8001610C(void *, s32 *, s32 *);
extern void RoomModel_Draw_80017F1C(void *, s32 *, void *, s32);

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern void func_80030200(s16 *, void *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);
extern void Model_Draw_80017CF4(void *, s32 *, Item *);

void Briefing_UpdateModels_801399DC(Item *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    Item *p;
    s32 k;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->flags & 1)) {
            continue;
        }
        if ((m1 = p->dirSteps) > 0) {
            dx = (p->dirToX - p->dirX) / m1;
            dy = (p->dirToY - p->dirY) / m1;
            dz = (p->dirToZ - p->dirZ) / m1;
            p->dirSteps = --m1;
            p->dirX += dx;
            p->dirY += dy;
            p->dirZ += dz;
        }
        if ((n = p->posSteps) > 0) {
            p->posX += (p->posToX - p->posX) / n;
            p->posY += (p->posToY - p->posY) / n;
            p->posZ += (p->posToZ - p->posZ) / n;
            p->posSteps = --n;
        }
        func_80030200(&p->dirX, m);
        Matrix_FromDirXZ_80014824(m, p->boneMats);
        p->animFrame++;
        tbl = p->anims;
        if (tbl[p->anim].end < p->animFrame) {
            if (p->loopAnim != -1) {
                p->animFrame = tbl[p->loopAnim].start;
                p->anim = p->loopAnim;
            } else {
                p->animFrame--;
            }
        }
        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        if (p->flags & 2) {
            if (D_800EC410_game.gameMode == 0x17) {
                continue;
            }
            if (D_8013B9D8_textCursor.pc == (u16 *)D_8013B090_script) {
                k = func_8002FB70(D_800EC410_game.frame << 4) / 80 + 0x96;
            } else {
                k = func_8002FB70(D_800EC410_game.frame << 4) / 50 + 0x8C;
            }
            Briefing_ClampVertsY_80139F18(1, p->model->vertCount, k);
            Model_Draw_80017CF4(D_800EC410_game.ot, &D_800EA120_vertWork, p);
            Briefing_ClampVertsY_80139F18(0, p->model->vertCount, k);
            Model_DrawWireframe_8001C938(D_800EC410_game.ot, &D_800EA120_vertWork, p);
            Briefing_CopySplitRow_80139E44(k);
        } else {
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            if (D_8013B9D8_textCursor.unk48 != 0) {
                RoomModel_Project_8001610C(D_800B4E24_roomModels + 0x80, &D_800E9D40_boneMat1, &D_800E7DC0_projVerts);
                RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, D_800B4E24_roomModels + 0x80, 0);
            }
        }
    }
}
