#include "ctx.h"
#include "pad.h"
#include "tag24.h"
#include "game.h"
#include "gadget.h"

typedef struct Entry {
    u32 ot[4126];
} Entry;

typedef struct DB {
    u8 pad[0x84];
    u32 ot[1];
    u8 pad88[16504 - 0x88];
} DB;

typedef struct EC230 {
    u8 pad0[8];
    s32 prims;                          // GadgetModel.prims
} EC230;

typedef struct E7DC0 {
    u8 pad0[0x140];
    u16 unk140;
    u16 unk142;
} E7DC0;

typedef struct Sprt {
    u8 tag[3];
    u8 len;
    u32 code;
    u8 pad8[3];
    u8 code2;
    s16 x;
    s16 y;
    u32 uvclut;
    u32 wh;
} Sprt;

extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern Pad D_800E53E0_pad;
extern s16 D_800EC388_playerCookies;
extern EC230 D_800EC230_radarSignalModel;
extern E7DC0 D_800E7DC0_projVerts;
extern u8 D_800EC300_playerDir[];
extern u8 D_800E9F00_gadgetBoneMat[];
extern u8 D_800F49D0_gadgetPoseMat[];

extern void Radar_DrawGadget_8009A5C8(void *, void *, void *, s32);
extern s32 Gadget_CanUse_8007CAA8(s32);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);
extern s32 Radar_SignalStrength_8009A284(void);
extern void Model_SetFlatColour_80020A40(void *, s32, s32, s32, s32);
extern void Model_EmitPrims_800180D8(void *, s32, void *);
extern void Sound_StopSE_80088144(s32, s16);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPitch_80087D00(s32, s16, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern s32 Radar_CanTrackMonkey_8009A25C(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Radar_UpdateGadget_80099E50(void) {
    s32 n;
    u32 *ot;
    u32 c;
    u8 *p;
    Gadgets *f;
    Game *g;
    DB *db;

    if (D_800EC410_game.freezeFlags & 1) {
        Radar_DrawGadget_8009A5C8(D_800E9F00_gadgetBoneMat, D_800F49D0_gadgetPoseMat, &D_800F51E0_gadgets.u.radar.dir, D_800EC410_game.frame << 7);
        return;
    }

    if (Gadget_CanUse_8007CAA8(2) != 0 && D_800E53E0_pad.state.s.right != 0 && D_800EC388_playerCookies > 0) {
        Vec_TurnTowardXZ_80066CF0(&D_800E53E0_pad.rightWorld, &D_800F51E0_gadgets.u.radar.dir, 0x155);
        n = Radar_SignalStrength_8009A284();
        Radar_DrawGadget_8009A5C8(D_800E9F00_gadgetBoneMat, D_800F49D0_gadgetPoseMat, &D_800F51E0_gadgets.u.radar.dir, D_800EC410_game.frame << 7);

        if (n > 0) {
            g = &D_800EC410_game;
            { Entry *e = (Entry *)g->db[0].ot; ot = (e + g->bufIdx)->ot + 1; }

            if (n < 0x15) {
                c = n * 8 + 0x20;
            } else {
                c = 0xFF;
            }

            c = c | (((c >> 1) << 16) | ((c >> 1) << 8));
            Model_SetFlatColour_80020A40(&D_800EC230_radarSignalModel, (D_800EC410_game.frame & 0x1F) << 8, 0, 6, c);
            Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800EC230_radarSignalModel.prims, &D_800E7DC0_projVerts);
            p = D_800EC410_game.prim;

            if (D_800EC410_game.frame % (0x28 - n) < 10) {
                ((Sprt *)p)->len = 5;
                ((Sprt *)p)->code = 0xE100023D;
                ((Sprt *)p)->code2 = 0x67;
                ((Sprt *)p)->x = D_800E7DC0_projVerts.unk140 - 0xF;
                ((Sprt *)p)->y = D_800E7DC0_projVerts.unk142 - 0x22;
                ((Sprt *)p)->uvclut = 0x713740A0;
                ((Sprt *)p)->wh = 0x200020;
                addp(ot, p);
                p += 0x18;
            }

            D_800EC410_game.prim = p;

            if (D_800F51E0_gadgets.u.radar.voiceSearch != -1) {
                Sound_StopSE_80088144(0x25, D_800F51E0_gadgets.u.radar.voiceSearch);
                D_800F51E0_gadgets.u.radar.voiceSearch = -1;
            }

            if (D_800F51E0_gadgets.u.radar.voiceSignal == -1) {
                D_800F51E0_gadgets.u.radar.voiceSignal = Sound_PlayLooped_800879B8(0, 0x26);
            } else {
                Sound_SetSEPitch_80087D00(0x26, D_800F51E0_gadgets.u.radar.voiceSignal, n * 80 + 0x1000);
                Pad_Vibrate_8001418C(1, n * 4 + 0x28, 2);
            }
        } else {
            Model_SetFlatColour_80020A40(&D_800EC230_radarSignalModel, ((D_800EC410_game.frame & 0x1F) << 8) | 0x20, 0, 6, 0x202020);
            Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800EC230_radarSignalModel.prims, &D_800E7DC0_projVerts);

            if (D_800F51E0_gadgets.u.radar.voiceSignal != -1) {
                Sound_StopSE_80088144(0x26, D_800F51E0_gadgets.u.radar.voiceSignal);
                D_800F51E0_gadgets.u.radar.voiceSignal = -1;
            }

            if (D_800F51E0_gadgets.u.radar.voiceSearch == -1) {
                D_800F51E0_gadgets.u.radar.voiceSearch = Sound_PlayLooped_800879B8(0, 0x25);
            }
        }
    } else {
        Vec_TurnTowardXZ_80066CF0(D_800EC300_playerDir, &D_800F51E0_gadgets.u.radar.dir, 0x155);
        Radar_DrawGadget_8009A5C8(D_800E9F00_gadgetBoneMat, D_800F49D0_gadgetPoseMat, &D_800F51E0_gadgets.u.radar.dir, 0);

        if (D_800F51E0_gadgets.u.radar.voiceSearch != -1) {
            Sound_StopSE_80088144(0x25, D_800F51E0_gadgets.u.radar.voiceSearch);
            D_800F51E0_gadgets.u.radar.voiceSearch = -1;
        }

        if (D_800F51E0_gadgets.u.radar.voiceSignal != -1) {
            Sound_StopSE_80088144(0x26, D_800F51E0_gadgets.u.radar.voiceSignal);
            D_800F51E0_gadgets.u.radar.voiceSignal = -1;
        }
    }

    if (D_800F51E0_gadgets.u.radar.hasTarget != 0 && Radar_CanTrackMonkey_8009A25C((s32)D_800F51E0_gadgets.u.radar.target) == 0) {
        D_800F51E0_gadgets.u.radar.hasTarget = 0;
    }
}
