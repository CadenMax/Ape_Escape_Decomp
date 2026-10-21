#include "ctx.h"
#include "pad.h"
#include "player.h"
#include "game.h"
#include "camera.h"
#include "gadget.h"

typedef struct Sub0 {
    u8 pad0[6];
    u16 vertCount;                      // 0x06 vertex count of Spike's model
} Sub0;

typedef struct Entry {
    s8 unk0[0x4078];
} Entry;

typedef struct M32 {
    u8 pad[0x20];
} M32;

typedef struct Scratch {
    u8 pad0[0x10];
    s16 waterPointX;                    // 0x10 x of (posX, waterY, posZ), projected to get the screen y of the water surface
    s16 waterPointY;                    // 0x12 Player.waterY
    s16 waterPointZ;                    // 0x14 Player.posZ
    u8 pad16[2];
    s32 shadowX;                        // 0x18 position passed to Shadow_Draw_8001F624: rootTrans[0], minus dir.vx >> 8 in states 0xE / 0xF
    s32 shadowY;                        // 0x1C rootTrans[1] (Shadow_Draw shrinks the shadow by (floorY - it) / 20 and skips it when this is below floorY)
    s32 shadowZ;                        // 0x20 rootTrans[2], minus dir.vz >> 8 in states 0xE / 0xF
    u8 pad24[0x3F4 - 0x24];
    u8 unk3F4;
} Scratch;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800E69C2_camLookMode;
extern Pad D_800E53E0_pad;
extern SVECTOR D_800F4BF0_boneAngles[];
extern s32 D_800E7980_viewMatrix[];
extern s32 D_800E7DC0_projVerts[];
extern s8 D_800EC392_heldGadget;
extern Gadgets D_800F51E0_gadgets;
extern SwimState D_800F5290_swim;
extern s16 D_800F4E8E_playerBlink;
extern s16 D_800EC388_playerCookies;
extern s32 D_800F52A0_swimShotTimer;
extern GadgetModel D_800EC1A0_waterNetModel;
extern M32 D_800E9F00_gadgetBoneMat;
extern GadgetModel D_800EC120_gadgetModels[];
extern M32 D_800E9D20_boneMats[];

extern void Anim_BlendFrames_80014FC0(Player *, s32, s32, s32);
extern s32 Anim_FramePtr_80015260(Player *, s32);
extern void Anim_BlendFramePtrs_8001528C(Player *, s32, s32, s32);
extern void Anim_DecodeFrame_80014D90(Player *);
extern void Matrix_Copy_80015F44(s32, void *);
extern void Matrix_FromDirYAxis_80014AA4(void *, void *, s32, s32);
extern void memset(void *, s32, s32);
extern s32 rsin(s32);
extern void ScaleMatrix(s32, VECTOR *);
extern void Model_BuildBoneMats_80015524(Player *, s32);
extern void Model_ProjectVerts_80016A80(Player *);
extern void SetRotMatrix(s32 *);
extern void SetTransMatrix(s32 *);
extern void Model_WobbleBelowWater_8001F454(s32 *, s32, s32);
extern void Model_EnvMapUVs_80016BB4(Player *);
extern void Model_DrawEnvMap_8001CE74(Entry *, s32 *, Player *);
extern void Effect_DrawTexturedSphere_8006E614(SVECTOR *, s32, s32, s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern u8 Math_StepToward_800463C4(s32, s32, s32);
extern void Model_Draw_80017CF4(Entry *, s32 *, void *);
extern void Gadget_StopSounds_8007A1E0(s32);
extern s32 Player_IsSwimming_80068BDC(void);
extern void Model_ProjectRigid_800161E0(void *, void *, s32 *);
extern void WaterNet_ShotStart_8007C678(void);
extern void WaterNet_ShotUpdate_8007C72C(void);
extern void Player_SwimSound_80068C20(void);
extern void Sound_StopSE_80088144(s32, s32);
extern void DashHoop_Update_800987C0(void);
extern void Slingshot_UpdateGadget_8009AE40(void);
extern void TimeNet_Draw_800990CC(void);
extern void StunClub_Update_8009A8E0(void);
extern void RCCar_DrawRemote_80099D24(void);
extern void MagicPunch_Update_8007A574(void);
extern void Propeller_Update_8009B2A0(void);
extern void Radar_UpdateGadget_80099E50(void);
extern void EmptyStub_8005E030(s32, s32);
extern void Shadow_Draw_8001F624(void *, s32, s32, s32);

static inline void squash(Player *p) {
    s32 t;
    VECTOR tmp;
    VECTOR v;
    s32 n;
    memset(&v, 0, 0x10);
    v.vx = 0x1000;
    t = rsin(p->squashTimer * 300);
    n = p->squashTimer;
    v.vz = 0x1000;
    v.vy = 0x1000 - (t * n) / 240;
    v.vy -= (n << 12) / 80;
    tmp = v;
    ScaleMatrix(p->boneMats, &tmp);
}

// Not the shadow (that is Shadow_Draw below): draws the player env-mapped plus a grey textured sphere,
// 0xC0 above his position, used instead of the normal draw while envMapDraw != 0.
static inline void shadow(Player *p, Scratch *sc) {
    VECTOR pad; // unused: places tmp/s1 at sp+0x20/0x28
    SVECTOR tmp;
    SVECTOR s1;
    Model_EnvMapUVs_80016BB4(p);
    sc->unk3F4 = 2;
    Model_DrawEnvMap_8001CE74((Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, p);
    memset(&s1, 0, 8);
    s1.vx = p->posX;
    s1.vy = p->posY - 0xC0;
    s1.vz = p->posZ;
    tmp = s1;
    Effect_DrawTexturedSphere_8006E614(&tmp, 0x180, 1, 0x404040);
}

void Player_Draw_80063688(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Player *p;
    Player *q;
    Player *w;
    Player *u;
    s32 sxy;
    GadgetModel *e;
    SwimState *r;
    s32 x, y, z;

    if (D_800EC410_game.playerMode == 0xC) {
        return;
    }

    p = &D_800EC2A0_player;
    if ((p->stateFlags & 0xF0) == 0x20 || p->blendTimer == 0xFFFF) {
        p->blendFrame = p->animFrame + 1;
        Anim_BlendFrames_80014FC0(p, p->animFrame, p->blendFrame, p->animFrac);
    } else if (p->blendTimer == 0xFFFE) {
        Anim_BlendFrames_80014FC0(p, p->animFrame, p->blendFrame, p->animFrac);
    } else if (p->blendTimer != 0) {
        Anim_BlendFramePtrs_8001528C(p, Anim_FramePtr_80015260(p, p->animFrame), p->blendPose, p->blendTimer * 819);
    } else {
        Anim_DecodeFrame_80014D90(p);
    }

    if (D_800EC2A0_player.flags & 1) {
        Matrix_Copy_80015F44(D_800EC2A0_player.boneMats, &D_800EC2A0_player.rootMat);
    } else {
        switch (D_800EC2A0_player.state) {
        case 0x46:
        case 0x47:
        case 0x4C:
            Matrix_FromDirYAxis_80014AA4(&D_800EC2A0_player.swimDir, &D_800EC2A0_player.yAxis, D_800EC2A0_player.boneMats, 1);
            break;
        default:
            Matrix_FromDirYAxis_80014AA4(&D_800EC2A0_player.dir, &D_800EC2A0_player.yAxis, D_800EC2A0_player.boneMats, 0);
            break;
        }
    }

    q = &D_800EC2A0_player;
    if (q->squashTimer > 0) {
        squash(q);
    }

    if (D_800E69C2_camLookMode == 1) {
        D_800F4BF0_boneAngles[3].vy -= D_800E53E0_pad.stick.b[2] * 4;
        D_800F4BF0_boneAngles[3].vz -= D_800E53E0_pad.stick.b[3] * 4;
    }

    Model_BuildBoneMats_80015524(q, D_800EC410_game.playerMode == 6 ? 7 : 3);
    Model_ProjectVerts_80016A80(q);

    if ((q->area >> 12) == 1 && (D_800EC410_game.cameraArea >> 12) != 1) {
        x = (u16)q->posX;
        y = (u16)q->waterY;
        z = (u16)q->posZ;
        sc->waterPointX = x;
        sc->waterPointY = y;
        sc->waterPointZ = z;
        SetRotMatrix(D_800E7980_viewMatrix);
        SetTransMatrix(D_800E7980_viewMatrix);
        gte_ldv0(&sc->waterPointX);
        gte_rtps();
        gte_ReadSXY2(sxy);
        Model_WobbleBelowWater_8001F454(D_800E7DC0_projVerts, ((Sub0 *)D_800EC2A0_player.model)->vertCount, sxy >> 16);
    }

    w = &D_800EC2A0_player;
    if (w->envMapDraw != 0) {
        shadow(w, sc);
    } else if (D_800E6990_cameraCtl.lookMode != 1 && D_800E6990_cameraCtl.slingshotAim != 1) {
        if (D_800F4E8E_playerBlink <= 0 || !(D_800F4E8E_playerBlink & 1)) {
            Light_SetMode_80015D78(2, w->colour[0] << 4, w->colour[1] << 4, w->colour[2] << 4);

            if (*(s32 *)w->colour != *(s32 *)w->colourTarget) {
                w->colour[0] = Math_StepToward_800463C4(w->colour[0], w->colourTarget[0], 4);
                w->colour[1] = Math_StepToward_800463C4(w->colour[1], w->colourTarget[1], 4);
                w->colour[2] = Math_StepToward_800463C4(w->colour[2], w->colourTarget[2], 4);
            }

            Model_Draw_80017CF4((Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, w);
            Light_SetMode_80015D78(3, 0, 0, 0);
        }
    }

    if (D_800E6990_cameraCtl.lookMode == 1) {
        if (D_800EC392_heldGadget == 4 && D_800F51E0_gadgets.u.dashHoop.dashing == 1) {
            D_800F51E0_gadgets.u.dashHoop.dashing = 0;
            D_800F51E0_gadgets.u.dashHoop.charge = 0;
            Gadget_StopSounds_8007A1E0(4);
        }
    } else if (Player_IsSwimming_80068BDC() != 0) {
        Model_ProjectRigid_800161E0(&D_800EC1A0_waterNetModel, &D_800E9F00_gadgetBoneMat, D_800E7DC0_projVerts);
        Model_Draw_80017CF4((Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800EC1A0_waterNetModel);

        if (D_800E6990_cameraCtl.lookMode != 1 && (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x400) &&
            D_800EC388_playerCookies > 0 && D_800F52A0_swimShotTimer == 0) {
            WaterNet_ShotStart_8007C678();
        }

        if (D_800F52A0_swimShotTimer > 0) {
            WaterNet_ShotUpdate_8007C72C();
        }

        Player_SwimSound_80068C20();
    } else {
        r = &D_800F5290_swim;
        if (r->voice != -1) {
            Sound_StopSE_80088144(r->voiceSe, r->voice);
            r->voice = -1;
            r->voiceSe = -1;
        }

        switch (D_800EC392_heldGadget) {
        default:
            e = &D_800EC120_gadgetModels[D_800EC392_heldGadget];
            Model_ProjectRigid_800161E0(e, &D_800E9D20_boneMats[e->model->bone], D_800E7DC0_projVerts);
            Model_Draw_80017CF4((Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
            break;
        case 4:
            DashHoop_Update_800987C0();
            break;
        case 3:
            Slingshot_UpdateGadget_8009AE40();
            break;
        case 1:
            TimeNet_Draw_800990CC();
            break;
        case 0:
            StunClub_Update_8009A8E0();
            break;
        case 7:
            RCCar_DrawRemote_80099D24();
            break;
        case 5:
            MagicPunch_Update_8007A574();
            break;
        case 6:
            Propeller_Update_8009B2A0();
            break;
        case 2:
            Radar_UpdateGadget_80099E50();
            break;
        case 9:
            break;
        }
    }

    EmptyStub_8005E030(1, 0xFFFFFF);

    u = &D_800EC2A0_player;
    sc->shadowX = u->rootTrans[0];
    sc->shadowY = u->rootTrans[1];
    sc->shadowZ = u->rootTrans[2];

    if ((u16)(u->state - 0xE) < 2) {
        sc->shadowX -= u->dir.vx >> 8;
        sc->shadowZ -= u->dir.vz >> 8;
    }

    if (D_800E6990_cameraCtl.lookMode != 1 && D_800E6990_cameraCtl.slingshotAim != 1 && u->notInPit != 0) {
        Shadow_Draw_8001F624(&sc->shadowX, u->groundY, 0x54, *(s32 *)&u->slopeX);
    }
}
