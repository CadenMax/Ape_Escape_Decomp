#include "ctx.h"
#include "textcursor.h"
#include "game.h"

extern Game D_800EC410_game;
extern TextCursor D_80139B70_textCursor;
extern s32 D_80139BBC_voiceTrack;

extern s32 Save_LevelStatus_80096660(s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Room_Level_80010CC0(s32);
extern s16 *TimeAttack_RankTimes_80097F40(s32);

// Sets the model-hide bits (ctl+0x48), the XA voice track (ctl+0x4C; D_80139BBC_voiceTrack in race mode 0x19) and the time-attack loop animation (ctl+0x50) for this results screen.
void Results_SelectVoiceAndRank_80138F8C(void) {
    s16 *p;
    s32 a3;
    s32 a1;

    D_80139B70_textCursor.unk48 = 0;
    D_80139B70_textCursor.xaTrack = 0;
    D_80139B70_textCursor.resultLoopAnim = 0;
    if (D_800EC410_game.gameMode == 0xC || D_800EC410_game.gameMode == 0x14) {
        if (Save_LevelStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(4) != 5) {
                D_80139B70_textCursor.unk48 |= 1;
            }
        }
        if (Save_LevelStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(5) != 5) {
                D_80139B70_textCursor.unk48 |= 2;
            }
        }
    }
    switch (D_800EC410_game.gameMode) {
    case 0xC:
        if (!(D_80139B70_textCursor.unk48 & 2)) {
            if (Save_LevelStatus_80096660(D_800EC410_game.level) >= 2) {
                D_80139B70_textCursor.xaTrack = 0x20;
            } else {
                D_80139B70_textCursor.xaTrack = 0x1F;
            }
        }
        break;
    case 0x14:
        p = TimeAttack_RankTimes_80097F40(Room_Level_80010CC0(D_800EC410_game.room));
        a3 = 0;
        a1 = 0;
        if (p[0] < (u32)D_800EC410_game.stageClock) {
            D_80139B70_textCursor.resultLoopAnim = 4;
            if (!(D_80139B70_textCursor.unk48 & 2)) {
                D_80139B70_textCursor.xaTrack = 0x25;
            }
        } else {
            if (p[0] >= (u32)D_800EC410_game.bestTime) {
                a3 = 1;
                if (p[1] >= (u32)D_800EC410_game.bestTime) {
                    a3 = 2;
                    if (p[2] >= (u32)D_800EC410_game.bestTime) {
                        a3 = 3;
                    }
                }
            }
            if (p[0] >= (u32)D_800EC410_game.stageClock) {
                a1 = 1;
                if (p[1] >= (u32)D_800EC410_game.stageClock) {
                    a1 = 2;
                    if (p[2] >= (u32)D_800EC410_game.stageClock) {
                        a1 = 3;
                    }
                }
            }
            if (a3 >= a1) {
                if ((u32)D_800EC410_game.stageClock < D_800EC410_game.bestTime) {
                    if (!(D_80139B70_textCursor.unk48 & 2)) {
                        D_80139B70_textCursor.xaTrack = 0x24;
                    }
                    D_80139B70_textCursor.resultLoopAnim = 3;
                } else {
                    D_80139B70_textCursor.xaTrack = 0;
                    D_80139B70_textCursor.resultLoopAnim = 8;
                }
            } else {
                switch (a1) {
                case 1:
                    D_80139B70_textCursor.xaTrack = 0x21;
                    D_80139B70_textCursor.resultLoopAnim = 5;
                    break;
                case 2:
                    D_80139B70_textCursor.xaTrack = 0x22;
                    D_80139B70_textCursor.resultLoopAnim = 6;
                    break;
                case 3:
                    D_80139B70_textCursor.xaTrack = 0x23;
                    D_80139B70_textCursor.resultLoopAnim = 7;
                    break;
                }
                if (D_80139B70_textCursor.unk48 & 2) {
                    D_80139B70_textCursor.xaTrack = 0;
                }
            }
        }
        break;
    case 0x19:
        if (D_800EC410_game.transitionReq.h == 8) {
            D_80139BBC_voiceTrack = 0x2A;
        } else {
            D_80139BBC_voiceTrack = 0x29;
        }
        break;
    }
}
