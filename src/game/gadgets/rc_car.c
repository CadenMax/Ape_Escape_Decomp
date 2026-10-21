// rc_car.c: the RC Car gadget (D_800F5AE0_rcCar: spawned, driven by the right stick, removed in
// water, on some floors or when hit, drawn with the remote), 0x80099440-0x80099DFC, RCCar_Spawn ..
// RCCar_DrawRemote in address order. One of the developers' original files, recovered from the link
// layout: nop padding closes the text on both sides (2 words after TimeNet_Draw, 1 before
// Radar_ResetGadget at 0x80099E00); no data of its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "gadget.h"
#include "rccar.h"
#include "collision.h"

// A 4 x s16 vector (an effect / shot position on the stack).
typedef struct Vec8 {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec8;

// A 3 x s16 vector (PlayerShot_Fire's direction argument).
typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

// The ground hit record Ground_GetHeight leaves in the scratchpad at 0x1F8003F0.
typedef struct GroundHitScratch {
    u8 pad0[8];
    u16 colFlags;                       // scratchpad hit record colFlags
    u16 unkA;
    u16 slopeX;                         // scratchpad hit record slopeX
    u16 slopeZ;                         // scratchpad hit record slopeZ
} GroundHitScratch;

extern RCCar D_800F5AE0_rcCar;
extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern Game D_800EC410_game;
extern s32 D_800F5B10_rcCarMoveX;
extern s32 D_800F5B18_rcCarMoveZ;
extern u8 D_800F5B40_rcCarDir[];
extern MATRIX D_800E7980_viewMatrix;
extern GadgetModel D_800EC120_gadgetModels[];
extern GadgetModel D_800EC1D0_rcCarModel;
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F47F0_poseMats[];
extern s32 D_800E7DC0_projVerts[];
extern s8 D_800EC392_heldGadget;

extern s32 Gadget_CanUse_8007CAA8(s32);
void RCCar_Remove_8009954C(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Collision_Remove_80072078(void *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern CollisionShape *Collision_AllocShape_80072280(void);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void Effect_SpawnZigzag_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void PlayerShot_Fire_80085700(void *, Vec3s16 *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void memset(void *, s32, s32);
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(GadgetModel *, MATRIX *, s32 *);
extern void Model_RainbowColours_8001D4C8(s32 *, s32);
extern void Model_DrawRainbow_8001D550(u32 *, s32 *, GadgetModel *);
extern void Model_Draw_80017CF4(u32 *, s32 *, GadgetModel *);
extern void RCCar_DrawSignal_8006D0A4(void);
extern void RCCar_SetSignalOrigin_8006D01C(MATRIX *);

void RCCar_Spawn_80099440(s32 x, s32 y, s32 z) {
    RCCar *p;

    if (Gadget_CanUse_8007CAA8(7) != 0) {
        p = &D_800F5AE0_rcCar;
        if (p->active != 0) {
            if (p->spawnTimer > 0) {
                return;
            }

            RCCar_Remove_8009954C();
        }

        p->active = 1;
        p->posX = x;
        p->posZ = z;
        p->posY = y;
        p->moveX = 0;
        p->moveY = 0;
        p->moveZ = 0;
        p->dir = D_800EC2A0_player.dir;
        p->yAxis = D_800EC2A0_player.yAxis;
        p->radius = 0x40;
        p->height = 0x40;
        p->contact = 0;
        Collision_Set_80071EA4(2, &p->posX, p);
        p->spawnTimer = 0xA;
    }
}

void RCCar_Remove_8009954C(void) {
    if (D_800F5AE0_rcCar.active != 0) {
        D_800F5AE0_rcCar.active = 0;
        Collision_Remove_80072078(&D_800F5AE0_rcCar.posX);
    }
}

// The RC Car (gadget 7) while it is out: Game_InGame calls it on every non-exit frame
// while D_800F5B50_rcCarActive (= rcCar.active) is set and freezeFlags & 1 is
// clear. It drives D_800F5AE0_rcCar from the right stick (magnitude
// D_800E53E0_pad+0x182, direction +0x19C) with gravity, registers an attack
// shape (Collision_Set type 6) while it moves fast enough, spawns effect 4
// every other frame while its speed is changing, and removes it (effect 0x102,
// SE 0x79) on a floor whose colFlags have bit 0 and type < 4, after 0x1F
// frames in water (area kind 1), or on contact 0xB (which also fires
// PlayerShot_Fire mode 6).
void RCCar_Update_80099588(void) {
    Vec3s16 pos;
    Vec8 shotPos;
    Vec8 tmp;
    GroundHitScratch *scr;
    CollisionShape *p;
    s32 y;
    s32 vx;
    s32 vz;
    s32 idx;
    s32 state;
    s32 dx;
    s32 dz;
    s32 nx;
    s32 nz;

    if (D_800F5AE0_rcCar.active == 0) {
        return;
    }

    if (D_800F5AE0_rcCar.moveY < -0xE) {
        D_800F5AE0_rcCar.moveY = -0xE;
    }

    D_800F5AE0_rcCar.moveY += 7;

    if (D_800F5AE0_rcCar.spawnTimer > 0) {
        D_800F5AE0_rcCar.spawnTimer--;
        D_800F5AE0_rcCar.moveX = (s16)D_800EC2A0_player.dir.vx >> 8;
        D_800F5AE0_rcCar.moveZ = (s16)D_800EC2A0_player.dir.vz >> 8;
        return;
    }

    y = Ground_GetHeight_80043420(D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ);
    if (D_800F5AE0_rcCar.posY >= y) {
        scr = (GroundHitScratch *)0x1F8003F0;
        D_800F5AE0_rcCar.yAxis.vy = 0x200;
        D_800F5AE0_rcCar.yAxis.vx = -(s16)scr->slopeX;
        D_800F5AE0_rcCar.yAxis.vz = -(s16)scr->slopeZ;
        VectorNormalSS(&D_800F5AE0_rcCar.yAxis, &D_800F5AE0_rcCar.yAxis);

        if (scr->colFlags & 1) {
            idx = (scr->colFlags >> 1) & 7;
            if (idx < 4) {
                if (idx >= 0) {
                    pos.x = D_800F5AE0_rcCar.posX;
                    pos.y = D_800F5AE0_rcCar.posY;
                    pos.z = D_800F5AE0_rcCar.posZ;
                    Effect_Spawn_80069918(0x102, &pos);
                    RCCar_Remove_8009954C();
                    Sound_PlaySE_800878D0(0x79);
                }
            }
        }
    }

    if (Gadget_CanUse_8007CAA8(7) != 0 && D_800EC2A0_player.heldGadget == 7 && D_800EC2A0_player.cookies > 0) {
        if (D_800F5AE0_rcCar.posY >= y) {
            state = D_800EC410_game.playerMode;
            if (state < 4 && state != 0) {
                vx = 0;
                vz = 0;
            } else {
                if (D_800E53E0_pad.rightMag != 0) {
                    Vec_TurnTowardXZ_80066CF0(&D_800E53E0_pad.rightWorld, &D_800F5B40_rcCarDir, 0x155);
                }

                vx = D_800F5AE0_rcCar.dir.vx * D_800E53E0_pad.rightMag / 12288;
                vz = D_800F5AE0_rcCar.dir.vz * D_800E53E0_pad.rightMag / 12288;
            }

            dx = (s16)((GroundHitScratch *)0x1F8003F0)->slopeX;
            dz = (s16)((GroundHitScratch *)0x1F8003F0)->slopeZ;

            if (dx < -0x200 || dx > 0x200) {
                vx = D_800F5B10_rcCarMoveX + 0xE00 / dx;
            }

            if (dz < -0x200 || dz > 0x200) {
                vz = D_800F5B18_rcCarMoveZ + 0xE00 / dz;
            }
        } else {
            vx = D_800F5AE0_rcCar.moveX;
            vz = D_800F5AE0_rcCar.moveZ;
        }

        if (D_800F5AE0_rcCar.moveX * D_800F5AE0_rcCar.moveX + D_800F5AE0_rcCar.moveZ * D_800F5AE0_rcCar.moveZ >= 0x385) {
            p = Collision_AllocShape_80072280();
            if (p != 0) {
                p->x = D_800F5AE0_rcCar.posX;
                p->y = D_800F5AE0_rcCar.posY - ((s16)D_800F5AE0_rcCar.height / 2);
                p->z = D_800F5AE0_rcCar.posZ;
                p->radius = 0x50;
                p->dir = D_800F5AE0_rcCar.dir;
                p->attack = 0x22;
                p->flags = 0x201;
                Collision_Set_80071EA4(6, p, &D_800F5AE0_rcCar);
            }
        }
    } else {
        vx = 0;
        vz = 0;
    }

    D_800F5AE0_rcCar.prevArea = D_800F5AE0_rcCar.area;
    D_800F5AE0_rcCar.area = Room_AreaAt_80079858(D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ);
    if ((D_800F5AE0_rcCar.area >> 12) == 1) {
        pos.x = D_800F5AE0_rcCar.posX;
        pos.y = D_800F5AE0_rcCar.posY;
        pos.z = D_800F5AE0_rcCar.posZ;

        if ((D_800F5AE0_rcCar.prevArea >> 12) != (D_800F5AE0_rcCar.area >> 12)) {
            Effect_Spawn_80069918(0x100, &pos);
            Sound_PlaySE_800878D0(0x72);
            D_800F5AE0_rcCar.areaTimer = 0;
        }

        D_800F5AE0_rcCar.areaTimer++;
        if ((s16)D_800F5AE0_rcCar.areaTimer >= 0x1F) {
            Effect_Spawn_80069918(0x102, &pos);
            Sound_PlaySE_800878D0(0x79);
            RCCar_Remove_8009954C();
        } else if ((D_800EC410_game.frame & 7) == 0) {
            Effect_SpawnZigzag_80070BD0(&D_800F5AE0_rcCar.posX, 1, 0, 0x60);
        }
    }

    if ((D_800F5AE0_rcCar.contact >> 28) == 0xB) {
        Sound_PlaySE_800878D0(0x79);
        shotPos.x = D_800F5AE0_rcCar.posX;
        shotPos.y = D_800F5AE0_rcCar.posY;
        shotPos.z = D_800F5AE0_rcCar.posZ;
        Effect_Spawn_80069918(0x102, &shotPos);
        tmp.x = 0;
        tmp.y = 0;
        tmp.z = 0;
        PlayerShot_Fire_80085700(&shotPos, (Vec3s16 *)&tmp, 6);
        RCCar_Remove_8009954C();
    }

    if (D_800F5AE0_rcCar.moveY < -7) {
        D_800F5AE0_rcCar.moveX = (D_800F5AE0_rcCar.moveX + vx) >> 2;
        D_800F5AE0_rcCar.moveZ = (D_800F5AE0_rcCar.moveZ + vz) >> 2;
        return;
    }

    nx = Math_StepToward_800463C4(D_800F5AE0_rcCar.moveX, vx, 4);
    nz = Math_StepToward_800463C4(D_800F5AE0_rcCar.moveZ, vz, 4);

    D_800F5AE0_rcCar.moveX = nx;
    D_800F5AE0_rcCar.moveZ = nz;

    if (((nx != vx) | (nz != vz)) != 0 && (D_800EC410_game.frame & 1) == 0) {
        memset(&tmp, 0, 8);
        tmp.x = D_800F5AE0_rcCar.posX;
        tmp.y = D_800F5AE0_rcCar.posY;
        tmp.z = D_800F5AE0_rcCar.posZ;
        shotPos = tmp;
        Effect_Spawn_80069918(4, &shotPos);
    }
}

// Draws the RC Car (D_800F5AE0_rcCar) when it is active (rainbow colours
// while spawnTimer > 0), then RCCar_DrawSignal. While gadget 7 is not held it
// also zeroes moveX/moveZ and adds 7 to moveY. Game_InGame calls it right
// after RCCar_Update (which it skips while freezeFlags & 1).
void RCCar_Draw_80099BC0(void) {
    MATRIX m;
    RCCar *p;
    GadgetModel *o;
    s32 *w;
    s32 tt;

    p = &D_800F5AE0_rcCar;
    // nested do/while(0): loop-depth weight puts p in s1 ahead of o; needed for the byte match
    do { do { do { tt = p->active; } while (0); } while (0); } while (0);
    if (tt == 0) {
        return;
    }

    Matrix_FromDirYAxis_80014AA4(&p->dir, &p->yAxis, &m, 0);
    m.t[0] = p->posX;
    m.t[1] = p->posY;
    m.t[2] = p->posZ;
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    // identical arms: the join stops cse turning o->unk0 into a %hi-based load
    if (p) {
        o = &D_800EC1D0_rcCarModel;
    } else {
        o = &D_800EC1D0_rcCarModel;
    }

    w = D_800E7DC0_projVerts;
    Model_ProjectRigid_800161E0(o, &m, w);

    if (p->spawnTimer > 0) {
        s32 k = o->model->vertCount;
        // do{}while(0) nests are global-alloc priority dials (w > p > o)
        do {
            Model_RainbowColours_8001D4C8(w, k);
            Model_DrawRainbow_8001D550(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, w, o);
        } while (0);
    } else {
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, w, o);
    }

    if (D_800EC392_heldGadget != 7) {
        D_800F5AE0_rcCar.moveX = 0;
        D_800F5AE0_rcCar.moveZ = 0;
        D_800F5AE0_rcCar.moveY += 7;
    }

    RCCar_DrawSignal_8006D0A4();
}

void RCCar_DrawRemote_80099D24(void) {
    Model_ProjectRigid_800161E0(&D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget],
                  &D_800E9D20_boneMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].model->bone],
                  D_800E7DC0_projVerts);
    RCCar_SetSignalOrigin_8006D01C(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].model->bone]);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts,
                  &D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget]);
}
