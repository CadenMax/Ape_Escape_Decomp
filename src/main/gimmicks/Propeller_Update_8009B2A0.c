#include "ctx.h"
#include "game.h"
#include "gadget.h"

typedef struct UnkArgSub { s32 x; } UnkArgSub;
typedef struct UnkArg80039E70 {
    UnkArgSub *model;                   // GadgetModel.model (model header)
    s8 unk4[0xC];
} UnkArg80039E70;
typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

extern Gadgets D_800F51E0_gadgets;
extern u16 D_800EC2FE_playerState;
extern UnkArg80039E70 D_800EC180_propellerModel;
extern UnkArg80039E70 D_800EC240_propellerFlyModel; // gadgetModels[18], drawn instead of propellerModel in player states 0x83-0x84; probably the spinning-blade model
extern UnkE9D20 D_800E9F00_gadgetBoneMat;
extern s32 D_800E7DC0_projVerts;
extern Game D_800EC410_game;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, UnkArg80039E70 *);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Propeller_FlightParticles_8006CF50(void);

void Propeller_Update_8009B2A0(void) {
    UnkArg80039E70 *p;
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
    Model_ProjectRigid_800161E0(p, &D_800E9F00_gadgetBoneMat, &D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
    if (D_800EC2FE_playerState >= 0x83 && D_800EC2FE_playerState < 0x85) {
        Propeller_FlightParticles_8006CF50();
    }
}
