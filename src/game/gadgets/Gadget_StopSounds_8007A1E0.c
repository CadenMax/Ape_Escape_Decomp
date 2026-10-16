#include "ctx.h"
#include "player.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern SwimState D_800F5290_swim;

extern void Sound_StopSE_80088144(s32, s16);

// Stops the sounds `gadget` left running (voices stored in
// D_800F51E0_gadgets, e.g. +0x48 for the Stun Club, +0x14/+0x16 for the Monkey
// Radar) with Sound_StopSE, then for any gadget the swim voice D_800F5290_swim.
// Callers: Gadget_Switch, Pause_Update (for the held gadget), Player_Draw and
// PlayerCond_EnterWater.
void Gadget_StopSounds_8007A1E0(s32 gadget) {
    switch (gadget) {
    case 6:
        if (D_800F51E0_gadgets.u.propeller.playing != 0) {
            if (D_800F51E0_gadgets.u.propeller.playing & 1) {
                Sound_StopSE_80088144(0x1D, D_800F51E0_gadgets.u.propeller.voiceA);
            }
            if (D_800F51E0_gadgets.u.propeller.playing & 2) {
                Sound_StopSE_80088144(0x1E, D_800F51E0_gadgets.u.propeller.voiceB);
            }
            D_800F51E0_gadgets.u.propeller.playing = 0;
        }
        break;
    case 0:
        if (D_800F51E0_gadgets.u.stunClub.voice != -1) {
            Sound_StopSE_80088144(0x3D, D_800F51E0_gadgets.u.stunClub.voice);
            D_800F51E0_gadgets.u.stunClub.voice = -1;
        }
        break;
    case 2:
        if (D_800F51E0_gadgets.u.radar.voiceSearch != -1) {
            Sound_StopSE_80088144(0x25, D_800F51E0_gadgets.u.radar.voiceSearch);
            D_800F51E0_gadgets.u.radar.voiceSearch = -1;
        }
        if (D_800F51E0_gadgets.u.radar.voiceSignal != -1) {
            Sound_StopSE_80088144(0x26, D_800F51E0_gadgets.u.radar.voiceSignal);
            D_800F51E0_gadgets.u.radar.voiceSignal = -1;
        }
        break;
    case 4:
        if (D_800F51E0_gadgets.u.dashHoop.voiceSpin != -1) {
            Sound_StopSE_80088144(0x2C, D_800F51E0_gadgets.u.dashHoop.voiceSpin);
            D_800F51E0_gadgets.u.dashHoop.voiceSpin = -1;
        }
        if (D_800F51E0_gadgets.u.dashHoop.voiceDash != -1) {
            Sound_StopSE_80088144(0x2C, D_800F51E0_gadgets.u.dashHoop.voiceDash);
            D_800F51E0_gadgets.u.dashHoop.voiceDash = -1;
        }
        break;
    }

    if (D_800F5290_swim.voice != -1) {
        Sound_StopSE_80088144(D_800F5290_swim.voiceSe, D_800F5290_swim.voice);
        D_800F5290_swim.voice = -1;
        D_800F5290_swim.voiceSe = -1;
    }
}
