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
// (tools/ape.py check-c enforces this).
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

// Event descriptors, event specs and modes, and the root counters, from Psy-Q's KERNEL.H (included by LIBAPI.H;
// ~/ape-tools/psyq/v45/INCLUDE), under Sony's own names, for the values the game passes to OpenEvent, DeliverEvent
// and StopRCnt.
#define DescHW 0xf0000000
#define DescRC 0xf2000000
#define HwCdRom (DescHW|0x03)           // CDROM decoder
#define HwSPU (DescHW|0x09)             // SPU
#define RCntCNT0 (DescRC|0x00)          // display pixel
#define RCntCNT1 (DescRC|0x01)          // horizontal sync
#define RCntCNT2 (DescRC|0x02)          // one-eighth of system clock
#define RCntCNT3 (DescRC|0x03)          // vertical sync target value fixed to 1
#define EvSpCOMP 0x0020                 // command completed
#define EvSpDR 0x0040                   // data ready
#define EvMdINTR 0x1000
#define EvMdNOINTR 0x2000

#endif // LIBAPI_H
