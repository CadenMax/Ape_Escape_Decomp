/*
 * mini2_inline.h — static inline helpers shared by MINI2.EXE units.
 *
 * These live in a header rather than beside their caller because Mizuchi's C
 * scan indexes every function it finds in a src/ file and then resolves that
 * name against the image's object files. A `static __inline__` helper is fully
 * inlined, so it has NO symbol in the object, the scan fails with `Symbol
 * "<name>" not found in object file`, and — because index-codebase prints that
 * as an Error but still exits 0 — the whole image's index aborts silently. The
 * next batch then runs with a stale mizuchi-db.json and dies at the atlas
 * guard. One inlined helper retires an entire image that way (mini2,
 * 2026-09-02).
 *
 * Moving the helper here is NOT what fixes that -- the scan reads headers too,
 * and only changed its complaint to `Unknown file magic`. What fixes it is
 * `include` being in the config's excludeFromScan (see _image_subs in ape.py).
 * The header is still the right home for a shared helper; just do not expect
 * the move alone to hide it from the scan.
 *
 * Keep C89 and GCC 2.7.2-clean, like ctx.h.
 */
#ifndef MINI2_INLINE_H
#define MINI2_INLINE_H

extern s16 D_8012D108_hypotTable[];

/* 2D distance via the 1024-entry arctan/scale table at D_8012D108_hypotTable. */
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

/*
 * The sequencer object's command stream (func_8010A3CC parses its header) and
 * the `read until a non-negative word` step, inlined by func_8010A02C and also
 * shipped standalone as func_8010A31C: the 0x8100 command ends the stream
 * (returns 1), 0x80xx sets unk3BC, any other negative word skips forward.
 */
typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x42];
    s32 unk4C;
    u8 pad50[0x1CC];
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    u8 pad222[0x106];
    s16 unk328;
    s16 unk32A;
    u8 pad32C[8];
    s32 unk334;
    u8 pad338[0x2A];
    s16 unk362;
    u8 pad364[0x3C];
    s16 unk3A0;
    s16 unk3A2;
    u8 pad3A4[0xC];
    u8 *unk3B0;
    s16 unk3B4;
    u8 pad3B6[2];
    u16 *unk3B8;
    s16 unk3BC;
} SeqObj;

extern u8 *D_800BCE80_anims;

static __inline__ s32 seq_next(SeqObj *o) {
    s16 v;

    v = *o->unk3B8++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->unk3B8 += v;
            break;
        case 0x8100:
            o->unk3B8 -= 2;
            return 1;
        case 0x8000:
            o->unk3BC = v & 0xFF;
            break;
        }
        v = *o->unk3B8++;
    }
    o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[v];
    return 0;
}

/*
 * The menu cursor step shipped standalone as func_801182B8 and inlined by
 * func_801168C0 (the game's header declared it inline): advance the frame
 * counter, move the cursor with the pad, clamp it to the table's entry count,
 * draw the cursor and report -1 when a confirm/cancel button fired.
 */
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MenuRect;

extern u8 *D_800BCE4C_hudOt;
extern s32 D_800BCE88_padPressed;
extern s16 D_800BCF30_menuCursor;
extern s16 D_800BCF32_menuTimer;
extern void func_80114F98(MenuRect *, u8 *, s32);
extern void func_80112038(s32);
extern void func_801154EC(u16 *, s32, MenuRect *);

static __inline__ s16 menu_step(u16 *tbl, s16 flag) {
    MenuRect r;
    s16 old;
    s16 n;
    s16 k;

    D_800BCF32_menuTimer++;
    old = D_800BCF30_menuCursor;
    n = tbl[0];
    if (D_800BCE88_padPressed & 0x1000) {
        D_800BCF30_menuCursor--;
    }
    if (D_800BCE88_padPressed & 0x4000) {
        D_800BCF30_menuCursor++;
    }
    if (D_800BCF30_menuCursor < 0) {
        D_800BCF30_menuCursor = 0;
    }
    if (D_800BCF30_menuCursor >= n) {
        D_800BCF30_menuCursor = n - 1;
    }
    if (old != D_800BCF30_menuCursor) {
        func_80112038(1);
    }
    k = -1;
    if (*(s32 *)tbl != 1) {
        k = D_800BCF32_menuTimer;
    }
    func_801154EC(tbl, k, &r);
    if (flag) {
        func_80114F98(&r, D_800BCE4C_hudOt + 0x38, 0xF);
    }
    if (D_800BCE88_padPressed & 0x860) {
        func_80112038(2);
        return -1;
    }
    return 0;
}

/* The two-digit counter draw shipped standalone as func_80118450 and inlined
 * by func_80116D74. */
typedef struct {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
} MenuTxt;

extern MenuTxt D_8012EED4_trainingTimeText;
extern void func_80104BA4(MenuTxt *);

static __inline__ void draw_number2(s16 n) {
    D_8012EED4_trainingTimeText.unk6 = n / 10 + 0x30;
    D_8012EED4_trainingTimeText.unk8 = n % 10 + 0x30;
    func_80104BA4(&D_8012EED4_trainingTimeText);
}

/* One frame of the menu screens: shipped standalone as func_80118140 and
 * inlined into func_80116B00's loops. The unit declares D_800BCE04_gameFlags itself
 * (func_80116B00 reads it signed) and defines MINI2_FRAME_STEP_A before the
 * include; other units never see this helper. */
#ifdef MINI2_FRAME_STEP_A
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern s16 D_800BCF46_notPaused;
extern void func_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void func_80114818(void);
extern void func_8010BC14(void);
extern void func_801027E0(s32, s32);
extern void func_8010C420(s32);
extern void func_80104D08(s32);
extern void func_8011C408(u8 *, u8 *, u8 *);

static __inline__ s32 frame_step_a(void) {
    func_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    D_800BCE04_gameFlags &= 0xDFFF;
    func_80114818();
    func_8010BC14();
    func_801027E0(D_800BCF46_notPaused, 2);
    func_8010C420(D_800BCF46_notPaused);
    func_80104D08(D_800BCF46_notPaused);
    func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xBFC);
    return 0;
}
#endif

#endif
