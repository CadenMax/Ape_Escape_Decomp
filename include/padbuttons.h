// padbuttons.h: the controller button bits, as the game builds them from a libpad receive buffer:
// ~((recv[2] << 8) | recv[3]). The main EXE's Pad (pad.h) and the three minigames (MINI1 Ski_StartFrame_8011FADC,
// MINI2 Boxing_BeginFrame_801135E8, MINI3 Banana_PadUpdate_801018A8) all build their button words this way.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef PADBUTTONS_H
#define PADBUTTONS_H

// Button bits of Pad.held / changed / repeat: ~((recv[2] << 8) | recv[3]) of the
// libpad receive buffer, so the upper 16 bits are always set. Verified in code:
// the d-pad (Pad_StickToDpad_800140D8 maps the left stick onto 0x1000-0x8000, menus step
// rows on 0x1000/0x4000), START 0x800 and SELECT 0x100 (Pause_Run_8007FAB0),
// the shoulders 1/2/4/8 (LevelSelect_Update_8013792C). The face buttons follow
// the libpad order and were checked in the running game (docs/pause-menu.md). The layout is Sony's
// PadRead one (Psy-Q LIBETC.H: PADLup = 1 << 12 ... PADRdown = 1 << 6, PADL2 = 1 << 0).
#define PAD_L2       0x0001
#define PAD_R2       0x0002
#define PAD_L1       0x0004
#define PAD_R1       0x0008
#define PAD_TRIANGLE 0x0010
#define PAD_CIRCLE   0x0020
#define PAD_CROSS    0x0040
#define PAD_SQUARE   0x0080
#define PAD_SELECT   0x0100
#define PAD_L3       0x0200
#define PAD_R3       0x0400
#define PAD_START    0x0800
#define PAD_UP       0x1000
#define PAD_RIGHT    0x2000
#define PAD_DOWN     0x4000
#define PAD_LEFT     0x8000
// Groups the code tests as one mask: the four shoulder buttons, the four face buttons (docs/pad.md: the
// demo abort mask 0x9F0 is START + SELECT + these) and the d-pad (Pad_StickToDpad_800140D8 fills these
// four from the left stick; Pad_Update_80013254 auto-repeats only them).
#define PAD_SHOULDER (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)
#define PAD_FACE     (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)
#define PAD_DPAD     (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)

#endif // PADBUTTONS_H
