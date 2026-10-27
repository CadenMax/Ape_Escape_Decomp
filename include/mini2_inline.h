// mini2_inline.h: static inline helpers shared by MINI2.EXE units.
// Keep C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINI2_INLINE_H
#define MINI2_INLINE_H

#include "libgpu.h"
#include "boxing.h"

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
// Boxing_TitleMenu_801168C0: advance the frame
// counter, move the cursor with the pad, clamp it to the table's entry count,
// draw the cursor and report -1 when a confirm/cancel button fired.
//
extern u32 *D_80135D50_hudOt;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern void Boxing_DrawFrame_80114F98(RECT *r, void *ot, u16 flags);
extern s16 Boxing_PlaySE_80112038(s16 idx);

static __inline__ s16 menu_step(u16 *tbl, s16 flag) {
    RECT r;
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
        Boxing_PlaySE_80112038(1);
    }

    k = -1;

    if (*(s32 *)tbl != 1) {
        k = D_80135E36_menuTimer;
    }

    // through the call type the shipped code used: it passes k sign-extended to a
    // full word, not as the u16 the definition takes (Boxing_MenuStep_801182B8 too)
    ((void (*)(s32 *, s32, RECT *))Boxing_DrawMenu_801154EC)((s32 *)tbl, k, &r);

    if (flag) {
        Boxing_DrawFrame_80114F98(&r, D_80135D50_hudOt + 0xE, 0xF);
    }

    if (D_80135D8C_padPressed & 0x860) {
        Boxing_PlaySE_80112038(2);
        return -1;
    }

    return 0;
}

//  The two-digit counter draw shipped standalone as Boxing_PrintTrainingTime_80118450 and inlined
// by Boxing_RunTraining_80116D74.
typedef struct {
    u8 pad0[6];                 // 0x00 file data: no code reads it, in retail or the 1999 prototype
    s16 secTensChar;            // tens digit character of the seconds (n / 10 + 0x30) in D_8012EED4_trainingTimeText
    s16 secOnesChar;            // ones digit character (n % 10 + 0x30)
    u8 padA[2];                 // 0x0A file data: no code reads it, in retail or the 1999 prototype
    s16 unkC;                   // 0x0C file data: no code reads it, in retail or the 1999 prototype
    s16 unkE;                   // 0x0E file data: no code reads it, in retail or the 1999 prototype
} MenuTxt;

extern MenuTxt D_8012EED4_trainingTimeText;

static __inline__ void draw_number2(s16 n) {
    D_8012EED4_trainingTimeText.secTensChar = n / 10 + 0x30;
    D_8012EED4_trainingTimeText.secOnesChar = n % 10 + 0x30;
    Boxing_PrintText_80104BA4(&D_8012EED4_trainingTimeText);
}

//  One frame of the menu screens: shipped standalone as func_80118140 and
// inlined into Boxing_RunDemo_80116B00's loops. The unit declares D_80135D08_gameFlags itself
// (Boxing_RunDemo_80116B00 reads it signed) and defines MINI2_FRAME_STEP_A before the
// include; other units never see this helper.
#ifdef MINI2_FRAME_STEP_A
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern s16 D_80135E4A_notPaused;
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);
// Declared as returning void (Sony's prototype in libgpu.h: u32 *ClearOTag(u32 *ot, int n)), as the unit declares it.
extern void ClearOTag(u32 *, s32);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);
// Declared as taking u32 * arguments (Sony's prototype in libgpu.h: void AddPrims(void *ot, void *p0, void *p1)),
// as the unit declares it.
extern void AddPrims(u32 *, u32 *, u32 *);

static __inline__ s32 frame_step_a(void) {
    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags &= 0xDFFF;
    Boxing_UpdateFight_80114818();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 2);
    // both take no argument, but the shipped calls still load the pause flag
    // into a0: called through the one-argument type they were compiled against
    ((void (*)(s32))Boxing_DrawParticles_8010C420)(D_80135E4A_notPaused);
    ((void (*)(s32))Boxing_EmptyStub_80104D08)(D_80135E4A_notPaused);
    AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);
    return 0;
}
#endif

#endif
