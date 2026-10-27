// libmcrd.h: Sony's Psy-Q libmcrd constants (the memory card library the game links: MemCardSync, MemCardAccept,
// MemCardCreateFile ...), under the SDK's own names and values, copied from Psy-Q's LIBMCRD.H
// (~/ape-tools/psyq/v45/INCLUDE). The game's own memory card code and types are in card.h.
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

#endif // LIBMCRD_H
