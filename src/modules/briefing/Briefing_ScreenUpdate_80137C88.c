#include "ctx.h"
#include "scriptctl.h"
#include "pad.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 rgbc;
    u32 xy;
    u32 wh;
} TileW;

typedef struct {
    u8 pad0[4];
    s16 unk4;                           // text event 0's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 pad6[6];
    s16 unkC;                           // text event 1's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 padE[6];
    s16 unk14;                          // text event 2's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 pad16[8];
    s8 event3Type;                      // type of text event 3 (-1 = draw nothing)
} Cfg;


extern Game D_800EC410_game;
extern ScriptCtl D_8013B9D8_scriptCtl;
extern s32 D_8013AEE0_state;
extern s16 D_8013B4BC_loading;
extern s16 D_8013B4BE_waitTimer;
extern u8 D_8013B730_models[];
extern Pad D_800E53E0_pad;

extern s32 Load_Poll_800116C0(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern s32 Room_Kind_80010CA4(s32);
extern void Briefing_LoadModels_80138138(s32);
extern void Briefing_BindExtraModel_801380DC(void);
extern void Briefing_SetCounterLimits_80138118(void);
extern void Briefing_RunScript_801385B0(void);
extern void Briefing_LookAt_80136000(SVECTOR *, SVECTOR *);
extern void RoomModels_Draw_80016F54(void);
extern void Briefing_UpdateModels_801399DC(void *);
extern void Sound_PlaySE_800878D0(s32);
extern void Briefing_DrawOpenWipe_80139FF0(s32, s32);
extern void Briefing_DrawCloseWipe_8013A144(s32, s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Briefing_AnimateFaceTexture_80136EAC(void);
extern void Briefing_DrawScanlines_8013A3F4(void);

extern Cfg D_8013AF24_textEvents;
extern void Load_StartTable_80011104(s32, s32);
extern void Briefing_DrawSwirl_8013AB40(void);

s32 Briefing_ScreenUpdate_80137C88(void) {
    SVECTOR sv;
    s32 x;
    s32 y;

    switch (D_8013AEE0_state) {
    case 0:
        if (D_8013B4BC_loading != 0 && Load_Poll_800116C0() < 0) {
            Sound_StopSEResetVolume_80086248();
            D_8013B4BC_loading = 0;
        }

        D_8013B4BE_waitTimer += 2;
        if (D_8013B4BE_waitTimer < 0x79) {
            return 0;
        }

        if (D_8013B4BC_loading != 0) {
            return 0;
        }

        D_8013B4BE_waitTimer = 0;
        Briefing_LoadModels_80138138(2);

        switch (D_800EC410_game.gameMode) {
        case 0xB:
            break;
        case 0x12:
            D_8013AF24_textEvents.unk4 = 3;
            break;
        case 0x17:
            D_8013AF24_textEvents.unk4 = 4;
            D_8013AF24_textEvents.unkC = 5;
            D_8013AF24_textEvents.unk14 = 6;
            D_8013AF24_textEvents.event3Type = -1;

            switch (D_800EC410_game.stage) {
            case 7:
                D_800EC410_game.selEra = 2;
                D_800EC410_game.selStage = 0;
                break;
            case 0xE:
                D_800EC410_game.selEra = 5;
                D_800EC410_game.selStage = 0;
                break;
            }
            break;
        }

        Briefing_RunScript_801385B0();
        Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
        Briefing_UpdateModels_801399DC(D_8013B730_models);
        D_8013AEE0_state = 1;
        D_8013B9D8_scriptCtl.wipePhase = 0;
        D_8013B9D8_scriptCtl.wipeStep = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        y = D_8013B9D8_scriptCtl.wipeStep;
        if (y < 6) {
            x = y * 192 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }

            y = 2;
        } else {
            x = 0xC0;
            y = (y - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }

        Briefing_DrawOpenWipe_80139FF0(x, y);

        if (++D_8013B9D8_scriptCtl.wipeStep >= 11) {
            D_8013B9D8_scriptCtl.wipePhase = 2;
        }

        return 0;
    case 2:
        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x860) || (s16)*D_8013B9D8_scriptCtl.pc == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_8013B4BC_loading = 2;
            D_8013AEE0_state = 3;
            D_8013B9D8_scriptCtl.wipePhase = 0;
            D_8013B9D8_scriptCtl.wipeStep = 10;
        }
        break;
    case 3:
        if (D_8013B4BC_loading == 1 && Load_Poll_800116C0() < 0) {
            D_8013B4BC_loading = 0;
        }

        if (D_8013B9D8_scriptCtl.wipePhase < 2) {
            y = D_8013B9D8_scriptCtl.wipeStep;
            if (y < 6) {
                x = y * 192 / 5;
                if (x > 0xC0) {
                    x = 0xC0;
                }

                y = 2;
            } else {
                x = 0xC0;
                y = (y - 5) * 30;
                if (y > 0x80) {
                    y = 0x80;
                }
            }

            Briefing_DrawCloseWipe_8013A144(x, y);

            if (--D_8013B9D8_scriptCtl.wipeStep < 0) {
                D_8013B9D8_scriptCtl.wipePhase = 2;
                Load_StartTable_80011104(1, D_800EC410_game.room);
                D_8013B4BC_loading = 1;

                if (D_800EC410_game.room != 0x13 && D_800EC410_game.room != 0x24) {
                    Sound_StopAndUnload_800870A8(1);
                }
            }
        }

        if (D_8013B4BC_loading == 0) {
            D_8013B4BC_loading = 1;
            return -1;
        }

        return 0;
    }

    Briefing_RunScript_801385B0();
    Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
    Briefing_UpdateModels_801399DC(D_8013B730_models);
    Briefing_DrawSwirl_8013AB40();
    return 0;
}
