// libpad.h: Sony's Psy-Q libpad constants (the controller library the game links: PadGetState, PadInfoMode,
// PadInfoAct ...), under the SDK's own names and values, copied from Psy-Q's LIBPAD.H (~/ape-tools/psyq/v45/INCLUDE).
// The game's controller block is in pad.h, the button bits in padbuttons.h; MINI3's copy of the library's own state
// is mini3_libpad.h. Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBPAD_H
#define LIBPAD_H

// PadGetState results
#define PadStateDiscon 0
#define PadStateFindPad 1
#define PadStateFindCTP1 2
#define PadStateFindCTP2 3
#define PadStateReqInfo 4
#define PadStateExecCmd 5
#define PadStateStable 6

// PadInfoMode's term argument
#define InfoModeCurID 1
#define InfoModeCurExID 2
#define InfoModeCurExOffs 3
#define InfoModeIdTable 4

// PadInfoAct's term argument
#define InfoActFunc 1
#define InfoActSub 2
#define InfoActSize 3
#define InfoActCurr 4
#define InfoActSign 5

// Functions, with the prototypes of Psy-Q's LIBPAD.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBPAD.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (tools/ape.py check-c enforces this).
#ifndef DECLARES_PadInitDirect
void PadInitDirect(u8 *, u8 *);
#endif
void PadStartCom(void);
void PadStopCom(void);
int PadGetState(int);
int PadInfoMode(int, int, int);
int PadInfoAct(int, int, int);
#ifndef DECLARES_PadSetActAlign
int PadSetActAlign(int, u8 *);
#endif
int PadSetMainMode(int socket, int offs, int lock);
void PadSetAct(int, u8 *, int);

#endif // LIBPAD_H
