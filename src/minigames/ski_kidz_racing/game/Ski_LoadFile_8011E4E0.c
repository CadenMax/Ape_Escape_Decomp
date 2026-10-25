#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

typedef struct Str17 {
    char s[17];
} Str17;

typedef struct CdFile {
    u8 pos[4];
    s32 size;
    char name[16];
} CdFile;

extern Block *D_801404B8_heapHead;
extern u8 *D_801404BC_heapEnd;
extern u8 *D_801404C0_heapHigh;
extern s32 D_801404B0_lastFileSize;
extern Str17 D_80100340_cdPrefix[];
extern Str17 D_80178170_pathBuf[];
extern char D_80100334_errFmt[];
extern u8 D_801793B8_loadSectorBuf[];
extern void strcat(char *, char *);
extern s32 CdSearchFile(CdFile *, char *);
extern s32 CdControl(s32, u8 *, u8 *);
extern void printf(char *, char *);
extern s32 CdRead(s32, u8 *, s32);
extern s32 CdReadSync(s32, u8 *);
extern s32 CdPosToInt(u8 *);
extern void CdIntToPos(s32, u8 *);
extern void bcopy(u8 *, u8 *, s32);

typedef struct {
    s16 flag;
    s16 pad[5];
} Panic;

extern Panic D_801FFFFF_heapPanic;
#define HEAP_PANIC() (D_801FFFFF_heapPanic.flag = 0)

static inline char *make_path(char *name) {
    D_80178170_pathBuf[0] = D_80100340_cdPrefix[0];
    strcat(D_80178170_pathBuf[0].s, name);
    return D_80178170_pathBuf[0].s;
}

static inline void *heap_alloc(s32 size) {
    Block *cur;
    Block *next;
    Block *blk;
    u8 *limit;

    size = (size + 0xB) & ~3;
    cur = D_801404B8_heapHead;
    do {
        next = cur->next;
        blk = (Block *)((u8 *)cur + cur->size);
        limit = (u8 *)next;

        if (next == 0) {
            limit = D_801404BC_heapEnd;
        }

        if (!(limit - (u8 *)blk < size)) {
            blk->next = next;
            blk->size = size;

            if (cur != blk) {
                cur->next = blk;
            }

            if (D_801404C0_heapHigh < (u8 *)cur + size) {
                D_801404C0_heapHigh = (u8 *)cur + size;
            }

            return (u8 *)blk + 8;
        }

        cur = next;
    } while (next != 0);

    return 0;
}

u8 *Ski_LoadFile_8011E4E0(char *name, u8 *dst) {
    CdFile file;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    u8 unused[8];
    u8 result[8];
    s32 size;
    s32 rem;
    s32 n;
    u8 *buf;

    while (CdSearchFile(&file, make_path(name)) == 0) {
    }
    while (CdControl(2, file.pos, 0) == 0) {
    }

    size = file.size;
    D_801404B0_lastFileSize = size;
    n = (size + 3) & ~3;

    if (dst != 0) {
        buf = dst;
    } else {
        buf = heap_alloc(n + 4);
        if (buf == 0) {
            if (name != 0) {
                printf(D_80100334_errFmt, name);
            }

            *(s16 *)0x801FFFFF = 0;
        }
    }

    rem = size & 0x7FF;

    if (size >= 0x800) {
        while (CdRead(size / 0x800, buf, 0x80) == 0) {
        }
        while (CdReadSync(0, result) > 0) {
        }
    }

    if (rem > 0) {
        if (size >= 0x800) {
            CdIntToPos(CdPosToInt(file.pos) + size / 0x800, file.pos);

            while (CdControl(2, file.pos, 0) == 0) {
            }
        }
        while (CdRead(1, D_801793B8_loadSectorBuf, 0x80) == 0) {
        }
        while (CdReadSync(1, result) > 0) {
        }

        bcopy(D_801793B8_loadSectorBuf, buf + (size - rem), rem + 1);
    }

    return buf;
}
