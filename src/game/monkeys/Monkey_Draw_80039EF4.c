#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct Snd {
    s32 unk0[4];
} Snd;

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;
extern MonkeyAttackSlot D_800AEC94_monkeyAttackSlots[];
extern u8 D_800AECD8_variantAttachModel[];
extern Snd D_800F46F0_monkeyAttachModels[];
extern Snd D_800F4770_monkeyAttachModel8;
extern Snd D_800EC240_propellerFlyModel; // gadgetModels[18], the model Propeller_Update draws in player states 0x83-0x84; here for action 0x1A in room 0x24
extern Snd D_800EC180_propellerModel;

extern s32 Monkey_IsSwimming_80033C20(void);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void ScaleMatrix(s32, VECTOR *);
extern void Model_BuildBoneMats_80015524(Monkey *, s32);
extern void Model_ProjectVerts_80016A80(Monkey *);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern void Model_Draw_80017CF4(void *, s32 *, Monkey *);
extern void Model_DrawWithClut_80017DB4(void *, s32 *, Monkey *, s32);
extern void Monkey_UpdateLamp_80039C58(void);
extern void Monkey_DrawAttached_80039E70(Snd *);
extern s32 Sound_StartLoop_8008839C(s32, s32, s32);
extern void Sound_StopLoop_800881A8(s32, s32);

// Draws D_800B4DC8_curMonkey (state 4, or state 3 when catchFlash % 3 == 0): builds
// its bone matrices (scaled while popStep <= 0), projects and draws the model (with the
// helmet-lamp CLUT unless LOD (+0xD5) is 3 or in the Monkey_StageKind368OrRoom46 mode),
// then the attached models: model 8 in room 0x46, a propeller model in room 0x24, one per
// attack slot with a nonzero count (not in actions 0x1E/0x20) and the variant's model.
// In room 0x24 it keeps loop sound 0x602D playing while the action (+0x78) is 0x1A.
void Monkey_Draw_80039EF4(void) {
    VECTOR v;
    Snd *snd;
    s16 i;
    s32 k;
    s32 t;
    Game *g;
    u8 *a;

    if (D_800B4DC8_curMonkey->state == 4 || (D_800B4DC8_curMonkey->state == 3 && (D_800B4DC8_curMonkey->catchFlash % 3) == 0)) {
        if (Monkey_IsSwimming_80033C20() != 0) {
            Matrix_FromDir_8001486C(&D_800B4DC8_curMonkey->dir, D_800B4DC8_curMonkey->boneMats);
        } else {
            Matrix_FromDirXZ_80014824(&D_800B4DC8_curMonkey->dir, D_800B4DC8_curMonkey->boneMats);
        }

        if (D_800B4DC8_curMonkey->popStep <= 0) {
            k = D_800B4DC8_curMonkey->popStep;

            if ((D_800B4DC8_curMonkey->flags.h[1] & 3) == 2) {
                v.vx = v.vy = v.vz = rcos(k << 10);
            } else if ((D_800B4DC8_curMonkey->flags.h[1] & 3) == 1) {
                v.vx = v.vy = v.vz = rsin(k << 10);
            }

            if ((D_800B4DC8_curMonkey->flags.h[1] & 3) == 1 || (D_800B4DC8_curMonkey->flags.h[1] & 3) == 2) {
                ScaleMatrix(D_800B4DC8_curMonkey->boneMats, &v);
            }
        }

        Model_BuildBoneMats_80015524(D_800B4DC8_curMonkey, 3);
        Model_ProjectVerts_80016A80(D_800B4DC8_curMonkey);

        if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, D_800B4DC8_curMonkey);
        } else if (D_800B4DC8_curMonkey->lod == 3) {
            Model_DrawWithClut_80017DB4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, D_800B4DC8_curMonkey, 0);
        } else {
            Monkey_UpdateLamp_80039C58();
            a = (u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            Model_DrawWithClut_80017DB4(a + 0x10, &D_800E7DC0_projVerts, D_800B4DC8_curMonkey,
                          D_800B4DC8_curMonkey->lampClut + D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].variant);
        }

        if (D_800EC410_game.room == 0x46) {
            Monkey_DrawAttached_80039E70(&D_800F4770_monkeyAttachModel8);
        }

        if (D_800EC410_game.room == 0x24) {
            if (D_800B4DC8_curMonkey->action == 0x1A) {
                snd = &D_800EC240_propellerFlyModel;

                if (D_800B4DC8_curMonkey->loopSnd1 == -1) {
                    D_800B4DC8_curMonkey->loopSnd1 = Sound_StartLoop_8008839C(1, 0x602D, D_800B4DC8_curMonkey->id);
                }
            } else {
                snd = &D_800EC180_propellerModel;

                if (D_800B4DC8_curMonkey->loopSnd1 != -1) {
                    Sound_StopLoop_800881A8(0x602D, D_800B4DC8_curMonkey->loopSnd1);
                    D_800B4DC8_curMonkey->loopSnd1 = -1;
                }
            }

            Monkey_DrawAttached_80039E70(snd);
        }

        if (D_800B4DC8_curMonkey->action != 0x1E && D_800B4DC8_curMonkey->action != 0x20) {
            for (i = 0; i < 8; i++) {
                if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[i].count != 0) {
                    k = D_800AEC94_monkeyAttackSlots[i].model;
                    if (k != -1) {
                        Monkey_DrawAttached_80039E70(&D_800F46F0_monkeyAttachModels[k]);
                    }
                }
            }
        }

        if (Monkey_StageKind368OrRoom46_80033A0C() == 0 && D_800B4DC8_curMonkey->lod != 3) {
            Monkey_DrawAttached_80039E70(&D_800F46F0_monkeyAttachModels[D_800AECD8_variantAttachModel[D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].variant >> 6]]);
        }
    }
}
