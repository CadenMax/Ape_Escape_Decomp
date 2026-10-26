#include "ctx.h"
#include "libcd.h"
#include "minigame_heap.h"
#include "boxing.h"

typedef struct Arc {
    CdlFILE file;
    s32 table[0x54];
} Arc;

extern Block *D_80135E0C_heapHead;
extern u8 *D_80135E10_heapEnd;
extern s32 D_80135E04_lastFileSize;
extern CdPath D_8010004C_cdPrefix[];
extern CdPath D_80168FD0_pathBuf[];
extern char D_80169010_packName[];
extern CdlFILE D_8016A238_packFile;
extern s32 D_8016A250_packToc[];
extern char D_80100040_errFmt[];
extern s32 strcmp(char *, char *);
extern void strcpy(char *, char *);
extern void strcat(char *, char *);
extern s32 CdSearchFile(CdlFILE *, char *);
extern s32 CdControl(s32, u8 *, u8 *);
extern s32 CdRead(s32, u8 *, s32);
extern s32 CdReadSync(s32, u8 *);
extern void bcopy(u8 *, void *, s32);
extern s32 CdPosToInt(CdlLOC *);
extern void CdIntToPos(s32, CdlLOC *);
extern void printf(char *, char *);

static inline char *make_path(char *name) {
    D_80168FD0_pathBuf[0] = D_8010004C_cdPrefix[0];
    strcat(D_80168FD0_pathBuf[0].s, name);
    return D_80168FD0_pathBuf[0].s;
}

static inline void *heap_alloc(s32 size) {
    Block *cur;
    Block *next;
    Block *blk;
    u8 *limit;

    size = (size + 0xB) & ~3;
    cur = D_80135E0C_heapHead;
    do {
        next = cur->next;
        blk = (Block *)((u8 *)cur + cur->size);
        limit = (u8 *)next;

        if (next == 0) {
            limit = D_80135E10_heapEnd;
        }

        if (!(limit - (u8 *)blk < size)) {
            blk->next = next;
            blk->size = size;

            if (cur != blk) {
                cur->next = blk;
            }

            return blk + 1;
        }

        cur = next;
    } while (next != 0);

    return 0;
}

u8 *Boxing_LoadFile_801112FC(char *name, u8 *dst) {
    CdlFILE file;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    u8 unused[8];
    u8 result[8];
    u8 sector[0x800];
    s32 size;
    s32 rem;
    s32 n;
    s16 idx;
    u8 *buf;

    if (name[0] == 0) {
        idx = name[1] * 2;

        if (strcmp(D_80169010_packName, name + 2) != 0) {
            strcpy(D_80169010_packName, name + 2);
            name = make_path(name + 2);
            while (CdSearchFile(&D_8016A238_packFile, name) == 0) {
            }
            while (CdControl(CdlSetloc, (u8 *)&D_8016A238_packFile.pos, 0) == 0) {
            }
            while (CdRead(1, sector, CdlModeSpeed) == 0) {
            }
            while (CdReadSync(1, result) > 0) {
            }

            bcopy(sector, D_8016A250_packToc, 0x150);
        }

        CdIntToPos(CdPosToInt(&D_8016A238_packFile.pos) + D_8016A250_packToc[idx] / 2048, &file.pos);
        file.size = D_8016A250_packToc[idx + 1];
    } else {
        name = make_path(name);
        while (CdSearchFile(&file, name) == 0) {
        }
    }
    while (CdControl(CdlSetloc, (u8 *)&file.pos, 0) == 0) {
    }

    size = file.size;
    D_80135E04_lastFileSize = size;
    n = (size + 3) & ~3;

    if (dst != 0) {
        buf = dst;
    } else {
        buf = heap_alloc(n + 4);
        if (buf == 0) {
            if (name != 0) {
                printf(D_80100040_errFmt, name);
            }

            *(s16 *)0x801FFFFF = 0;
        }
    }

    rem = size % 0x800;

    if (size >= 0x800) {
        while (CdRead(size / 0x800, buf, CdlModeSpeed) == 0) {
        }
        while (CdReadSync(0, result) > 0) {
        }
    }

    if (rem > 0) {
        if (size >= 0x800) {
            CdIntToPos(CdPosToInt(&file.pos) + size / 0x800, &file.pos);

            while (CdControl(CdlSetloc, (u8 *)&file.pos, 0) == 0) {
            }
        }
        while (CdRead(1, sector, CdlModeSpeed) == 0) {
        }
        while (CdReadSync(1, result) > 0) {
        }

        bcopy(sector, buf + (size - rem), rem + 1);
    }

    return buf;
}
