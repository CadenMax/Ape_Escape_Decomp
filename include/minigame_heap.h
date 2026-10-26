// minigame_heap.h: the block heap MINI1.EXE (Ski_Alloc / Ski_Free ...) and MINI2.EXE (Boxing_InitHeap /
// Boxing_Free ...) each carry a copy of, and their file loaders' path buffer. Keep this header C89 and GCC 2.7.2-clean,
// like ctx.h.
#ifndef MINIGAME_HEAP_H
#define MINIGAME_HEAP_H

// A heap block header; the block's data follows it.
typedef struct Block {
    struct Block *next;     // 0x0 the next block
    s32 size;               // 0x4 bytes the block takes, header included (the next block may start at cur + size); 0 = freed
} Block;

// Not a variable: a halfword store to the odd address 0x801FFFFF raises an address-error exception, the heap code's
// deliberate crash on a bad free or a corrupt block.
typedef struct Panic {
    s16 flag;               // 0x0
    s16 pad[5];             // 0x02 only the halfword store to 0x801FFFFF matters; the rest of this fake struct is never
                            //      touched
} Panic;

// The files declare D_801FFFFF_heapPanic themselves: as a Panic, or (Ski_Decompress_8011E748, Boxing_Decompress_801116E0)
// as an s16 in .data, which keeps its stores out of the gp-relative small data the bytes do not use there.
#define HEAP_PANIC() (D_801FFFFF_heapPanic.flag = 0)

// The 17-byte path buffer of the file loaders (MINI1 Ski_LoadFile_8011E4E0, MINI2 Boxing_LoadFile_801112FC): the CD
// prefix (D_80100340_cdPrefix / D_8010004C_cdPrefix) is copied into the path buffer as one struct, then the name
// is appended.
typedef struct CdPath {
    char s[17];             // 0x0
} CdPath;

#endif // MINIGAME_HEAP_H
