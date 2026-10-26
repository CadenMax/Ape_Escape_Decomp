// mini2_inline.h: static inline helpers shared by MINI2.EXE units.
// Keep C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINI2_INLINE_H
#define MINI2_INLINE_H

extern s16 D_8012D108_hypotTable[];

// 2D distance via the 1024-entry arctan/scale table at D_8012D108_hypotTable.
static __inline__ s32 dist2d(s32 x, s32 y) {
    if (x == 0 && y == 0) {
        return 0;
    }

    if (x < 0) {
        x = -x;
    }

    if (y < 0) {
        y = -y;
    }

    if (x < y) {
        return (D_8012D108_hypotTable[(x << 10) / y] * y) >> 10;
    }

    return (D_8012D108_hypotTable[(y << 10) / x] * x) >> 10;
}


// The menu cursor step shipped standalone as Boxing_MenuStep_801182B8 and inlined by
// func_801168C0: advance the frame
// counter, move the cursor with the pad, clamp it to the table's entry count,
// draw the cursor and report -1 when a confirm/cancel button fired.
//
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MenuRect;

extern u32 *D_80135D50_hudOt;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern void func_80114F98(MenuRect *, u32 *, s32);
extern void func_80112038(s32);
extern void func_801154EC(u16 *, s32, MenuRect *);

static __inline__ s16 menu_step(u16 *tbl, s16 flag) {
    MenuRect r;
    s16 old;
    s16 n;
    s16 k;

    D_80135E36_menuTimer++;
    old = D_80135E34_menuCursor;
    n = tbl[0];

    if (D_80135D8C_padPressed & 0x1000) {
        D_80135E34_menuCursor--;
    }

    if (D_80135D8C_padPressed & 0x4000) {
        D_80135E34_menuCursor++;
    }

    if (D_80135E34_menuCursor < 0) {
        D_80135E34_menuCursor = 0;
    }

    if (D_80135E34_menuCursor >= n) {
        D_80135E34_menuCursor = n - 1;
    }

    if (old != D_80135E34_menuCursor) {
        func_80112038(1);
    }

    k = -1;

    if (*(s32 *)tbl != 1) {
        k = D_80135E36_menuTimer;
    }

    func_801154EC(tbl, k, &r);

    if (flag) {
        func_80114F98(&r, D_80135D50_hudOt + 0xE, 0xF);
    }

    if (D_80135D8C_padPressed & 0x860) {
        func_80112038(2);
        return -1;
    }

    return 0;
}

//  The two-digit counter draw shipped standalone as Boxing_PrintTrainingTime_80118450 and inlined
// by func_80116D74.
typedef struct {
    u8 pad0[6];
    s16 secTensChar;            // tens digit character of the seconds (n / 10 + 0x30) in D_8012EED4_trainingTimeText
    s16 secOnesChar;            // ones digit character (n % 10 + 0x30)
    u8 padA[2];
    s16 unkC;
    s16 unkE;
} MenuTxt;

extern MenuTxt D_8012EED4_trainingTimeText;
extern void func_80104BA4(MenuTxt *);

static __inline__ void draw_number2(s16 n) {
    D_8012EED4_trainingTimeText.secTensChar = n / 10 + 0x30;
    D_8012EED4_trainingTimeText.secOnesChar = n % 10 + 0x30;
    func_80104BA4(&D_8012EED4_trainingTimeText);
}

//  One frame of the menu screens: shipped standalone as func_80118140 and
// inlined into func_80116B00's loops. The unit declares D_80135D08_gameFlags itself
// (func_80116B00 reads it signed) and defines MINI2_FRAME_STEP_A before the
// include; other units never see this helper.
#ifdef MINI2_FRAME_STEP_A
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern s16 D_80135E4A_notPaused;
extern void func_801135E8(s32);
extern void func_80119B08(u32 *, s32);
extern void func_80114818(void);
extern void func_8010BC14(void);
extern void func_801027E0(s32, s32);
extern void func_8010C420(s32);
extern void func_80104D08(s32);
extern void func_8011C408(u32 *, u32 *, u32 *);

static __inline__ s32 frame_step_a(void) {
    func_801135E8(1);
    func_80119B08(D_80135D90_curOt, 0x400);
    func_80119B08(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags &= 0xDFFF;
    func_80114818();
    func_8010BC14();
    func_801027E0(D_80135E4A_notPaused, 2);
    func_8010C420(D_80135E4A_notPaused);
    func_80104D08(D_80135E4A_notPaused);
    func_8011C408(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);
    return 0;
}
#endif

#endif
