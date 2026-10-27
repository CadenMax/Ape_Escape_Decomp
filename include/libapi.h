// libapi.h: Sony's Psy-Q libapi functions the game calls (events, threads, critical sections, the root
// counters, Exec, the Kanji ROM), with the prototypes of Psy-Q's LIBAPI.H (~/ape-tools/psyq/v45/INCLUDE).
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBAPI_H
#define LIBAPI_H

struct EXEC;                            // Sony's KERNEL.H: an executable's header (Exec)

// Functions, with the prototypes of Psy-Q's LIBAPI.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBAPI.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (docs/naming.md, Code style).
s32 StopRCnt(u32);
#ifndef DECLARES_OpenEvent
s32 OpenEvent(u32, s32, s32, s32 (*func)());
#endif
s32 CloseEvent(s32);
#ifndef DECLARES_EnableEvent
s32 EnableEvent(s32);
#endif
void DeliverEvent(u32, u32);
#ifndef DECLARES_OpenTh
s32 OpenTh(s32 (*func)(), u32, u32);
#endif
int CloseTh(s32);
#ifndef DECLARES_Exec
s32 Exec(struct EXEC *, s32, char **);
#endif
int EnterCriticalSection(void);
void ExitCriticalSection(void);
#ifndef DECLARES_Krom2RawAdd
s32 Krom2RawAdd(u32);
#endif
void ChangeClearPAD(s32);

#endif // LIBAPI_H
