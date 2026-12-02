// libmcrd.h: Sony's Psy-Q libmcrd constants, callback type and functions (the memory card library the game links:
// MemCardSync, MemCardAccept, MemCardCreateFile ...), under the SDK's own names and values, copied from Psy-Q's
// LIBMCRD.H (~/ape-tools/psyq/v45/INCLUDE). The game's own memory card code and types are in card.h.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBMCRD_H
#define LIBMCRD_H

// The function a MemCardSync / MemCardCallback result belongs to
#define McFuncExist 1
#define McFuncAccept 2
#define McFuncReadFile 3
#define McFuncWriteFile 4
#define McFuncReadData 5
#define McFuncWriteData 6

// Results (MemCardSync, MemCardCallback, MemCardCreateFile, MemCardFormat ...)
#define McErrNone 0
#define McErrCardNotExist 1
#define McErrCardInvalid 2
#define McErrNewCard 3
#define McErrNotFormat 4
#define McErrFileNotExist 5
#define McErrAlreadyExist 6
#define McErrBlockFull 7
#define McErrExtend 0x8000

// A MemCardCallback callback: the function that finished and its result.
typedef void (*MemCB)(s32 cmds, s32 rslt);

// Functions, with the prototypes of Psy-Q's LIBMCRD.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBMCRD.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (tools/ape.py check-c enforces this).
void MemCardInit(s32 val);
void MemCardStart(void);
s32 MemCardExist(s32 chan);
s32 MemCardAccept(s32 chan);
void MemCardClose(void);
#ifndef DECLARES_MemCardReadFile
s32 MemCardReadFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes);
#endif
#ifndef DECLARES_MemCardWriteFile
s32 MemCardWriteFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes);
#endif
s32 MemCardCreateFile(s32 chan, char *file, s32 blocks);
s32 MemCardFormat(s32 chan);
s32 MemCardSync(s32 mode, s32 *cmds, s32 *rslt);
#ifndef DECLARES_MemCardCallback
MemCB MemCardCallback(MemCB func);
#endif

#endif // LIBMCRD_H
