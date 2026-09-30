#include "ctx.h"
#include "pad.h"

typedef struct {
    s16 active;
    u16 id;
    void *ptr;
} Slot;

extern s16 D_801391A8;
extern s16 D_801391B0;
extern s16 D_801391B2;
extern s16 D_801391B4;
extern s16 D_801391B6;
extern s16 D_801391BA;
extern s16 D_801391BC;
extern u8 D_80139200[];
extern u8 D_801391EC[];
extern s8 D_80139180[];
extern u8 D_80139108[];
extern u8 D_80138FC8[];
extern Slot D_80139368[];
extern Pad D_800E53E0_pad;

extern s32 MonkeyBook_NthString_80136A88(u8 *, s32);
extern s32 MonkeyBook_TextWidth_80136120(s32);
extern void MonkeyBook_DrawText_80136000(s32, s32, s32, s32);
extern void MonkeyBook_DrawClearMarks_80137D40(void);
extern void MonkeyBook_DrawMonkeyStats_80138428(void);
extern void MonkeyBook_DrawPortrait_801388A4(void);
extern void MonkeyBook_DrawBluePanel_80136160(s32, s32, s32, s32);
extern void MonkeyBook_DrawSpinningModel_80138978(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 MonkeyBook_BuildMonkeyList_80136FF0(void);
extern void MonkeyBook_LoadMonkeyData_80137308(s32);

s32 MonkeyBook_DetailPage_801378C4(void) {
    s32 a;
    s32 b;
    s32 i;
    u32 pad;

    a = MonkeyBook_NthString_80136A88(D_80139108, D_801391EC[D_801391BA]);
    b = MonkeyBook_NthString_80136A88(D_80138FC8, D_80139180[D_80139200[D_801391BA]]);
    MonkeyBook_DrawText_80136000(a, 0xC0 - MonkeyBook_TextWidth_80136120(a) / 2, 0x18, 1);
    MonkeyBook_DrawText_80136000(b, 0xC0 - MonkeyBook_TextWidth_80136120(b) / 2, 0x2A, 0);
    MonkeyBook_DrawClearMarks_80137D40();
    MonkeyBook_DrawMonkeyStats_80138428();
    MonkeyBook_DrawPortrait_801388A4();
    MonkeyBook_DrawBluePanel_80136160(0xC, 0x40, 0x160, 0xA0);
    MonkeyBook_DrawSpinningModel_80138978();
    if (D_801391B6 != 1) {
        return 0;
    }
    pad = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (pad & 0x2000) {
        i = D_801391B0 + 1;
        D_801391B2 = D_801391B4;
        for (; i < D_801391B4; i++) {
            if (D_80139368[i].active == 1) {
                D_801391B2 = i;
                break;
            }
        }
        if (D_801391B2 >= D_801391B4) {
            Sound_PlaySE_800878D0(0);
            if (D_80139200[D_801391BA + 1] <= D_801391BC) {
                D_801391BA++;
                MonkeyBook_BuildMonkeyList_80136FF0();
                D_801391B2 = 0;
                D_801391B0 = 0;
            } else {
                D_801391B0 = D_801391B2 = D_801391B4 - 1;
            }
            D_801391A8 = 1;
            return 0;
        }
        Sound_PlaySE_800878D0(0);
        MonkeyBook_LoadMonkeyData_80137308(D_801391B2);
    } else if (pad & 0x8000) {
        D_801391B2 = -1;
        for (i = D_801391B0 - 1; i >= 0; i--) {
            if (D_80139368[i].active == 1) {
                D_801391B2 = i;
                break;
            }
        }
        if (D_801391B2 < 0) {
            Sound_PlaySE_800878D0(0);
            if (--D_801391BA >= 0) {
                MonkeyBook_BuildMonkeyList_80136FF0();
                D_801391B0 = D_801391B2 = D_801391B4 - 1;
            } else {
                D_801391BA = 0;
                D_801391B2 = 0;
                D_801391B0 = 0;
            }
            D_801391A8 = 1;
            return 0;
        }
        Sound_PlaySE_800878D0(0);
        MonkeyBook_LoadMonkeyData_80137308(D_801391B2);
    } else if (pad & 0xFFFF) {
        Sound_PlaySE_800878D0(1);
        D_801391A8 = 1;
    }
    return 0;
}
