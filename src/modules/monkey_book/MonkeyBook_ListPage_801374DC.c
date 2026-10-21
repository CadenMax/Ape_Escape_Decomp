#include "ctx.h"
#include "pad.h"

typedef struct {
    s16 active;
    u16 id;
    void *ptr;
} Slot;

typedef struct {
    s16 x;
    s16 y;
    u8 text[0x20];
} Label;

extern s16 D_801391B0_cursor;
extern s16 D_801391B4_monkeyCount;
extern s16 D_801391B6_fadeState;
extern s16 D_801391BA_stageIdx;
extern s16 D_801391BC_furthestStage;
extern s16 D_801391BE_stageSlide;
extern u8 D_80139200_stageOrder[];
extern u8 D_801391EC_stageEra[];
extern s8 D_80139180_stageNameIndex[];
extern u8 D_80139108_eraNames[];
extern u8 D_80138FC8_stageNames[];
extern Label D_80138F80_listLabels[];
extern Slot D_80139368_monkeyList[];
extern Pad D_800E53E0_pad;
extern s32 D_800E5548_padRepeat;

extern s32 MonkeyBook_NthString_80136A88(u8 *, s32);
extern s32 MonkeyBook_TextWidth_80136120(s32);
extern void MonkeyBook_DrawText_80136000(s32, s32, s32, s32);
extern void MonkeyBook_DrawButtonIcons_80137C04(void);
extern void MonkeyBook_DrawClearMarks_80137D40(void);
extern void MonkeyBook_DrawMonkeyGrid_80137EF8(void);
extern void MonkeyBook_DrawBluePanel_80136160(s32, s32, s32, s32);
extern void MonkeyBook_DrawSpinningModel_80138978(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 MonkeyBook_BuildMonkeyList_80136FF0(void);
extern void MonkeyBook_LoadMonkeyData_80137308(s32);

s32 MonkeyBook_ListPage_801374DC(void) {
    s32 a;
    s32 b;
    u32 pad;

    a = MonkeyBook_NthString_80136A88(D_80139108_eraNames, D_801391EC_stageEra[D_801391BA_stageIdx]);
    b = MonkeyBook_NthString_80136A88(D_80138FC8_stageNames, D_80139180_stageNameIndex[D_80139200_stageOrder[D_801391BA_stageIdx]]);
    MonkeyBook_DrawText_80136000(a, 0xC0 - MonkeyBook_TextWidth_80136120(a) / 2, 0x18, 1);
    MonkeyBook_DrawText_80136000(b, 0xC0 - MonkeyBook_TextWidth_80136120(b) / 2, 0x2A, 0);
    MonkeyBook_DrawButtonIcons_80137C04();
    MonkeyBook_DrawText_80136000((s32)D_80138F80_listLabels[0].text, D_80138F80_listLabels[0].x, D_80138F80_listLabels[0].y, 0);
    MonkeyBook_DrawText_80136000((s32)D_80138F80_listLabels[1].text, D_80138F80_listLabels[1].x, D_80138F80_listLabels[1].y, 0);
    MonkeyBook_DrawClearMarks_80137D40();
    MonkeyBook_DrawMonkeyGrid_80137EF8();
    MonkeyBook_DrawBluePanel_80136160(0xC, 0x40, 0x160, 0x90);
    MonkeyBook_DrawSpinningModel_80138978();

    if (D_801391B6_fadeState != 1) {
        return 0;
    }

    if (D_801391BE_stageSlide != 0) {
        if (D_801391BE_stageSlide > 0) {
            D_801391BE_stageSlide--;
        }

        if (D_801391BE_stageSlide < 0) {
            D_801391BE_stageSlide++;
        }

        if (abs(D_801391BE_stageSlide) == 15) {
            MonkeyBook_BuildMonkeyList_80136FF0();
        }

        return 0;
    }

    pad = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (pad & 0x800) {
        Sound_PlaySE_800878D0(1);
        return -1;
    }

    if (pad & 0x20) {
        if (D_80139368_monkeyList[D_801391B0_cursor].active == 1) {
            Sound_PlaySE_800878D0(3);
            MonkeyBook_LoadMonkeyData_80137308(D_801391B0_cursor);
            return 0;
        }

        Sound_PlaySE_800878D0(0x30);
        return 0;
    }

    if (D_800E53E0_pad.repeat == 4) {
        if (--D_801391BA_stageIdx < 0) {
            D_801391BA_stageIdx = 0;
        } else {
            Sound_PlaySE_800878D0(0xB);
            D_801391BE_stageSlide = -0x1E;
        }
    }

    if (D_800E5548_padRepeat == 8 && D_801391BE_stageSlide == 0 && D_80139200_stageOrder[D_801391BA_stageIdx + 1] <= D_801391BC_furthestStage) {
        D_801391BA_stageIdx++;
        Sound_PlaySE_800878D0(0xB);
        D_801391BE_stageSlide = 0x1E;
    }

    if (D_800E5548_padRepeat == 0x8000) {
        if (--D_801391B0_cursor < 0) {
            D_801391B0_cursor = 0;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x1000) {
        D_801391B0_cursor -= 8;
        if (D_801391B0_cursor < 0) {
            D_801391B0_cursor += 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x2000) {
        if (++D_801391B0_cursor >= D_801391B4_monkeyCount) {
            D_801391B0_cursor = D_801391B4_monkeyCount - 1;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x4000) {
        D_801391B0_cursor += 8;
        if (D_801391B0_cursor >= D_801391B4_monkeyCount) {
            D_801391B0_cursor -= 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    }

    return 0;
}
