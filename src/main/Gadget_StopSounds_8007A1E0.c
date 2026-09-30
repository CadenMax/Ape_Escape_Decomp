#include "ctx.h"
#include "gadget.h"

typedef struct Struct800F51E0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s8 unk24[0x24];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
} Struct800F51E0;

extern Gadgets D_800F51E0_gadgets;
extern Struct800F51E0 D_800F5290_swim;

extern void Sound_StopSE_80088144(s32, s16);

// Stops the sounds `gadget` left running (voices stored in
// D_800F51E0_gadgets, e.g. +0x48 for the Stun Club, +0x14/+0x16 for the Monkey
// Radar) with Sound_StopSE. Pause_Update calls it for the held gadget.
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

    if (D_800F5290_swim.unk18 != -1) {
        Sound_StopSE_80088144(D_800F5290_swim.unk1A, D_800F5290_swim.unk18);
        D_800F5290_swim.unk18 = -1;
        D_800F5290_swim.unk1A = -1;
    }
}
