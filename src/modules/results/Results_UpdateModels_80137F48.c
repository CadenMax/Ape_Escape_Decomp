#include "ctx.h"
#include "scriptctl.h"
#include "game.h"

typedef struct Pair {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} Pair;

typedef struct Item {
    u8 pad0[0x14];
    s32 boneMats;                       // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation (index into anims)
    s16 dirX;                           // facing direction x
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end
    u16 flags;                          // bit 0 = active (updated and drawn)
    Pair *anims;                        // {start, end} per animation
    s16 dirToX;                         // facing lerp destination x
    s16 dirToY;                         // facing lerp destination y
    s16 dirToZ;                         // facing lerp destination z
    s16 dirSteps;                       // frames left in the facing lerp
    s16 posToX;                         // position lerp destination x
    s16 posToY;                         // position lerp destination y
    s16 posToZ;                         // position lerp destination z
    s16 posSteps;                       // frames left in the position lerp
} Item;

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern ScriptCtl D_80139B70_scriptCtl;

extern void VectorNormalSS(s16 *, void *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);
extern void Model_Draw_80017CF4(void *, s32 *, Item *);

void Results_UpdateModels_80137F48(Item *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    Item *p;
    s32 bit;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->flags & 1)) {
            continue;
        }

        bit = 1 << i;
        if (D_80139B70_scriptCtl.unk48 & bit) {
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

        VectorNormalSS(&p->dirX, m);
        Matrix_FromDirXZ_80014824(m, p->boneMats);
        p->animFrame++;
        tbl = p->anims;
        if (tbl[p->anim].end < p->animFrame) {
            p->animFrame = tbl[p->loopAnim].start;
            p->anim = p->loopAnim;
        }

        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
    }
}
