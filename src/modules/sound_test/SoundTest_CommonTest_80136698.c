#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern char D_80136ABC_strCommonTest[];
extern char D_80136ACC_strAllSeStop[];
extern char D_80136AE4_strExit[];
extern char D_80136AF8_strSeStatus[];
extern s32 D_80136B44_seId;
extern s32 D_80136B4C_page;
extern s32 D_80136FD0_commonSeB;
extern s32 D_80136FD4_commonSeNo;
extern s32 D_80136FD8_commonSeV;

extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0(char *, ...);
extern s32 Sound_PlaySE_800878D0(s32);
extern void Sound_StopAllSE_800A350C(s32);
extern void Sound_GetSEInfo_80088620(s32, s32 *, s32 *);

// "Common Test": Up/Down choose SE 0..0xAB, Circle/Square play it, Select
// stops all SEs, Start returns to the main menu. Prints
// "SE [id] B[prog] No[key] V[handle]": Sound_GetSEInfo's prog / key of the SE table entry and
// the handle the last Sound_PlaySE returned. Nothing is loaded for this page.
s32 SoundTest_CommonTest_80136698(void) {
    s32 temp;

    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0(D_80136ABC_strCommonTest);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0(D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        return 0;
    }

    if (D_800E53E0_pad.repeat & 0x1000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0) {
            D_80136B44_seId = 0xAB;
        }
    } else if (D_800E53E0_pad.repeat & 0x4000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xAC) {
            D_80136B44_seId = 0;
        }
    } else if (D_800E53E0_pad.repeat & 0x80) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x20) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x100) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FD0_commonSeB, &D_80136FD4_commonSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0(D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FD0_commonSeB, D_80136FD4_commonSeNo, D_80136FD8_commonSeV);
    return 0;
}
