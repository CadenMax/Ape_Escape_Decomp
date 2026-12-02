// libetc.h: Sony's Psy-Q libetc functions the game calls (VSync, the callbacks, the video mode), with the
// prototypes of Psy-Q's LIBETC.H (~/ape-tools/psyq/v45/INCLUDE). Keep this header C89 and GCC 2.7.2-clean,
// like ctx.h.
#ifndef LIBETC_H
#define LIBETC_H

// Functions, with the prototypes of Psy-Q's LIBETC.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBETC.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (tools/ape.py check-c enforces this).
int ResetCallback(void);
int StopCallback(void);
int VSync(int mode);
#ifndef DECLARES_VSyncCallback
int VSyncCallback(void (*f)(void));
#endif
s32 GetVideoMode(void);
s32 SetVideoMode(s32 mode);

// Video modes (SetVideoMode / GetVideoMode), from Psy-Q's LIBETC.H.
#define MODE_NTSC 0
#define MODE_PAL 1

#endif // LIBETC_H
