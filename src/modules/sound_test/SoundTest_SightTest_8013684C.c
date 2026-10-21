#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern s32 D_80136B44_seId;
extern s32 D_80136B48_bgmMuted;
extern s32 D_80136B4C_page;
extern s32 D_80136FDC_sightSeB;
extern s32 D_80136FE0_sightSeNo;
extern s32 D_80136FE4_sightSeV;
extern char D_80136ACC_strAllSeStop[];
extern char D_80136AE4_strExit[];
extern char D_80136AF8_strSeStatus[];
extern char D_80136B18_strSightTest[];
extern char D_80136B28_strBgmMute[];

extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0();
extern s32 Sound_PlaySE_800878D0(s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_SetVolume_800863BC(s32, s32);
extern void Sound_StopAllSE_800A350C(s32);
extern void Sound_GetSEInfo_80088620(s32, s32 *, s32 *);

// "Sight Test": like the Common Test but for SE 0xAC..0xC4, after MainMenu loaded the chosen
// set's file as sound bank kind 2, plus R1 to mute/unmute the BGM (volume 0 / 0x30). Start returns and
// calls main's Sound_StopAndUnload_800870A8(1), which stops the BGM, SEs and loops and closes the banks.
s32 SoundTest_SightTest_8013684C(void) {
    s32 temp;

    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0(D_80136B18_strSightTest);
    DebugText_SetPos_8008C4A0(0x82, 0xB4);
    DebugText_Printf_8008C7D0(D_80136B28_strBgmMute);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0(D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        Sound_StopAndUnload_800870A8(1);
        return 0;
    }

    if (D_800E53E0_pad.repeat & 0x1000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0xAC) {
            D_80136B44_seId = 0xC4;
        }
    } else if (D_800E53E0_pad.repeat & 0x4000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xC5) {
            D_80136B44_seId = 0xAC;
        }
    } else if (D_800E53E0_pad.repeat & 8) {
        if (D_80136B48_bgmMuted != 0) {
            Sound_SetVolume_800863BC(0x7F, 0x30);
        } else {
            Sound_SetVolume_800863BC(0x7F, 0);
        }

        D_80136B48_bgmMuted = D_80136B48_bgmMuted == 0;
    } else if (D_800E53E0_pad.repeat & 0x80) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x20) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x100) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FDC_sightSeB, &D_80136FE0_sightSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0(D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FDC_sightSeB, D_80136FE0_sightSeNo, D_80136FE4_sightSeV);
    return 0;
}
