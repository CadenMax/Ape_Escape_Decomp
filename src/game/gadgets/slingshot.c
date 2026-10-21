// slingshot.c: the Slingshot's and the Propeller's per-frame gadget updates (the Slingshot: gadget
// switch, lock-on, its model, fork and pouch points and the band; the Propeller: its looped sounds and
// model), 0x8009AE40-0x8009B488, Slingshot_UpdateGadget and Propeller_Update. One of the developers'
// original files, recovered from the link layout: nop padding closes the text on both sides (2 words
// after StunClub_DrawModel, 2 before Vehicle_RequestBoard at 0x8009B490); no data of its own
// (build/tu-map/main.tsv).
#include "ctx.h"
#include "pad.h"
#include "player.h"
#include "game.h"
#include "gadget.h"

// IR1..IR3 read one at a time -- local, gte_extra.h style
#define gte_ReadIR1( r0 ) __asm__ volatile ( "mfc2   %0, $9" : "=r"( r0 ) )
#define gte_ReadIR2( r0 ) __asm__ volatile ( "mfc2   %0, $10" : "=r"( r0 ) )
#define gte_ReadIR3( r0 ) __asm__ volatile ( "mfc2   %0, $11" : "=r"( r0 ) )
#define gte_ReadSZ2( r0 ) __asm__ volatile ( "mfc2   %0, $18" : "=r"( r0 ) )

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

// The Slingshot band: a gouraud line through three points (fork L, pouch, fork R), terminated.
typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 term;
} LineG3;

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern u16 D_800EC2FE_playerState;
extern Gadgets D_800F51E0_gadgets;
extern u8 D_800E69D6_camSlingshotAim;
extern GadgetModel D_800EC150_slingshotModel;
extern GadgetModel D_800EC180_propellerModel;
extern GadgetModel D_800EC240_propellerFlyModel; // gadgetModels[18], drawn instead of propellerModel in player states 0x83-0x84
extern MATRIX D_800E9F00_gadgetBoneMat;
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800F49D0_gadgetPoseMat[];
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern s16 D_800F5204_slingPouchSet;
extern SVECTOR D_800F51E4;
extern SVECTOR D_800F51EC_slingForkL;
extern SVECTOR D_800F51F4_slingPouch;

extern void Gadget_Switch_8007ACC4(s32, s32);
extern void Slingshot_UpdateLockOn_8007A38C(void);
extern void Slingshot_ClearLockOns_8007A364(void);
extern void Model_ProjectRigid_800161E0(GadgetModel *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, GadgetModel *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Propeller_FlightParticles_8006CF50(void);

// ---- Slingshot ---------------------------------------------------------------

void Slingshot_UpdateGadget_8009AE40(void) {
    s32 one;
    s32 a, b, c;
    s32 ax, ay, az;
    s32 bx, by, bz;
    s32 z;
    s32 y;
    LineG3 *p;

    if (D_800EC410_game.inputLock != 0xB && (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x400)) {
        Gadget_Switch_8007ACC4(3, 3);
    }

    if (D_800EC2FE_playerState == 0x83) {
        if (D_800F51E0_gadgets.slingAmmoType + 1 == 3 && D_800F51E0_gadgets.slingAmmoGuided != 0) {
            Slingshot_UpdateLockOn_8007A38C();
        }
    } else {
        Slingshot_ClearLockOns_8007A364();
    }

    one = 1;
    if (D_800E69D6_camSlingshotAim == one) {
        return;
    }

    Model_ProjectRigid_800161E0(&D_800EC150_slingshotModel, &D_800E9F00_gadgetBoneMat, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800EC150_slingshotModel);
    SetRotMatrix(&D_800F49D0_gadgetPoseMat[0]);
    SetTransMatrix(&D_800F49D0_gadgetPoseMat[0]);
    gte_ldv0(&D_800EC150_slingshotModel.verts[1]);
    gte_rtv0tr();
    gte_ReadIR1(ax);
    gte_ReadIR2(ay);
    D_800F51E0_gadgets.u.slingshot.forkR.vx = ax;
    gte_ReadIR3(ax);
    D_800F51E0_gadgets.u.slingshot.forkR.vy = ay;
    D_800F51E0_gadgets.u.slingshot.forkR.vz = ax;
    gte_ldv0(&D_800EC150_slingshotModel.verts[5]);
    gte_rtv0tr();
    gte_ReadIR1(bx);
    gte_ReadIR2(by);
    D_800F51E0_gadgets.u.slingshot.forkL.vx = bx;
    gte_ReadIR3(bx);
    D_800F51E0_gadgets.u.slingshot.forkL.vy = by;
    D_800F51E0_gadgets.u.slingshot.forkL.vz = bx;

    if (D_800F51E0_gadgets.u.slingshot.pouchSet == 0) {
        D_800F51E0_gadgets.u.slingshot.pouch.vy = (D_800F51E0_gadgets.u.slingshot.forkL.vy + D_800F51E0_gadgets.u.slingshot.forkR.vy) >> one;
        D_800F51E0_gadgets.u.slingshot.pouch.vz = (D_800F51E0_gadgets.u.slingshot.forkL.vz + D_800F51E0_gadgets.u.slingshot.forkR.vz) >> one;
        D_800F51E0_gadgets.u.slingshot.pouchSet = one;
        D_800F51E0_gadgets.u.slingshot.pouch.vx = (D_800F51E0_gadgets.u.slingshot.forkL.vx + D_800F51E0_gadgets.u.slingshot.forkR.vx) >> one;
    } else {
        switch (D_800EC2A0_player.state) {
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x85:
        case 0x86:
            SetRotMatrix(&D_800F49D0_gadgetPoseMat[1]);
            SetTransMatrix(&D_800F49D0_gadgetPoseMat[1]);
            gte_ldv0(D_800EC2A0_player.verts + 0xA28);
            gte_rtv0tr();
            gte_ReadIR1(a);
            gte_ReadIR2(b);
            D_800F51E0_gadgets.u.slingshot.pouch.vx = a;
            gte_ReadIR3(a);
            D_800F51E0_gadgets.u.slingshot.pouch.vy = b;
            D_800F51E0_gadgets.u.slingshot.pouch.vz = a;
            break;
        default:
            D_800F51E0_gadgets.u.slingshot.pouch.vx = (D_800F51E0_gadgets.u.slingshot.pouch.vx + ((D_800F51E0_gadgets.u.slingshot.forkL.vx + D_800F51E0_gadgets.u.slingshot.forkR.vx) >> 1)) >> 1;
            D_800F51E0_gadgets.u.slingshot.pouch.vy = (D_800F51E0_gadgets.u.slingshot.pouch.vy + ((D_800F51E0_gadgets.u.slingshot.forkL.vy + 0x40 + D_800F51E0_gadgets.u.slingshot.forkR.vy) >> 1)) >> 1;
            D_800F51E0_gadgets.u.slingshot.pouch.vz = (D_800F51E0_gadgets.u.slingshot.pouch.vz + ((D_800F51E0_gadgets.u.slingshot.forkL.vz + D_800F51E0_gadgets.u.slingshot.forkR.vz) >> 1)) >> 1;
            break;
        }

        D_800F5204_slingPouchSet = 1;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = (LineG3 *)D_800EC410_game.prim;
    gte_ldv3(&D_800F51EC_slingForkL, &D_800F51F4_slingPouch, &D_800F51E4);
    gte_rtpt();
    p->c0 = 0x667788;
    p->c1 = 0xCCBBBB;
    p->tag.len = 7;
    ((u8 *)&p->c0)[3] = 0x58;
    p->c2 = 0x667788;
    p->term = 0x55555555;
    ((u8 *)&p->c2)[3] = 0;
    gte_ReadSZ2(z);

    if (z < 0xA40) {
        gte_stsxy3(&p->xy0, &p->xy1, &p->xy2);
        p->tag.addr = (*(Tag *)((u8 *)(D_800EC410_game.db[0].ot + (z >> 2)) + D_800EC410_game.bufIdx * sizeof(DrawBuffer))).addr;
        (*(Tag *)((u8 *)(D_800EC410_game.db[0].ot + (z >> 2)) + D_800EC410_game.bufIdx * sizeof(DrawBuffer))).addr = (u32)p;
        p++;
        D_800EC410_game.prim = (u8 *)p;
    }
}

// ---- Propeller ---------------------------------------------------------------

void Propeller_Update_8009B2A0(void) {
    GadgetModel *p;
    s16 id;
    s32 v;

    switch ((u32)D_800F51E0_gadgets.u.propeller.playing) {
    case 0:
        v = D_800EC2FE_playerState;
        if (v >= 0x80) {
            if (v < 0x83) {
                id = Sound_PlayLooped_800879B8(0, 0x1D);
                D_800F51E0_gadgets.u.propeller.voiceA = id;

                if (id != -1) {
                    D_800F51E0_gadgets.u.propeller.playing = 1;
                }
            } else if (v < 0x85) {
                id = Sound_PlayLooped_800879B8(0, 0x1E);
                D_800F51E0_gadgets.u.propeller.voiceB = id;

                if (id != -1) {
                    D_800F51E0_gadgets.u.propeller.playing = 2;
                }
            }
        }
        break;
    case 1:
        v = D_800EC2FE_playerState;
        if (v < 0x83) {
            if (v >= 0x80) {
                break;
            }
        }

        id = D_800F51E0_gadgets.u.propeller.voiceA;
        if (id != -1) {
            Sound_StopSE_80088144(0x1D, id);
        }

        D_800F51E0_gadgets.u.propeller.playing = 0;
        break;
    case 2:
        v = D_800EC2FE_playerState;
        if (v < 0x85) {
            if (v >= 0x83) {
                break;
            }
        }

        id = D_800F51E0_gadgets.u.propeller.voiceB;
        if (id != -1) {
            Sound_StopSE_80088144(0x1E, id);
        }

        D_800F51E0_gadgets.u.propeller.playing = 0;
        break;
    }

    v = D_800EC2FE_playerState;
    if (v < 0x85) {
        if (v >= 0x83) {
            p = &D_800EC240_propellerFlyModel;
        } else {
            p = &D_800EC180_propellerModel;
        }
    } else {
        p = &D_800EC180_propellerModel;
    }

    Model_ProjectRigid_800161E0(p, &D_800E9F00_gadgetBoneMat, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, p);

    if (D_800EC2FE_playerState >= 0x83 && D_800EC2FE_playerState < 0x85) {
        Propeller_FlightParticles_8006CF50();
    }
}
