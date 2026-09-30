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

typedef struct Arc {
    CdFile file;
    s32 table[0x54];
} Arc;

extern Block *D_800BCF08_heapHead;
extern u8 *D_800BCF0C_heapEnd;
extern s32 D_800BCF00_lastFileSize;
extern Str17 D_8010004C_cdPrefix[];
extern Str17 D_80168FD0_pathBuf[];
extern char D_80169010_packName[];
extern CdFile D_8016A238_packFile;
extern s32 D_8016A250_packToc[];
extern char D_80100040_errFmt[];
extern s32 func_80118768(char *, char *);
extern void func_801187D8(char *, char *);
extern void func_801186B8(char *, char *);
extern s32 func_8011F508(CdFile *, char *);
extern s32 func_8011D8D4(s32, u8 *, u8 *);
extern s32 func_80120578(s32, u8 *, s32);
extern s32 func_80120714(s32, u8 *);
extern void func_80118638(u8 *, void *, s32);
extern s32 func_8012094C(u8 *);
extern void func_80120848(s32, u8 *);
extern void func_80118958(char *, char *);

static inline char *make_path(char *name) {
    D_80168FD0_pathBuf[0] = D_8010004C_cdPrefix[0];
    func_801186B8(D_80168FD0_pathBuf[0].s, name);
    return D_80168FD0_pathBuf[0].s;
}

static inline void *heap_alloc(s32 size) {
    Block *cur;
    Block *next;
    Block *blk;
    u8 *limit;

    size = (size + 0xB) & ~3;
    cur = D_800BCF08_heapHead;
    do {
        next = cur->next;
        blk = (Block *)((u8 *)cur + cur->size);
        limit = (u8 *)next;
        if (next == 0) {
            limit = D_800BCF0C_heapEnd;
        }
        if (!(limit - (u8 *)blk < size)) {
            blk->next = next;
            blk->size = size;
            if (cur != blk) {
                cur->next = blk;
            }
            return (u8 *)blk + 8;
        }
        cur = next;
    } while (next != 0);
    return 0;
}

u8 *Boxing_LoadFile_801112FC(char *name, u8 *dst) {
    CdFile file;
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
        if (func_80118768(D_80169010_packName, name + 2) != 0) {
            func_801187D8(D_80169010_packName, name + 2);
            name = make_path(name + 2);
            while (func_8011F508(&D_8016A238_packFile, name) == 0) {
            }
            while (func_8011D8D4(2, D_8016A238_packFile.pos, 0) == 0) {
            }
            while (func_80120578(1, sector, 0x80) == 0) {
            }
            while (func_80120714(1, result) > 0) {
            }
            func_80118638(sector, D_8016A250_packToc, 0x150);
        }
        func_80120848(func_8012094C(D_8016A238_packFile.pos) + D_8016A250_packToc[idx] / 2048, file.pos);
        file.size = D_8016A250_packToc[idx + 1];
    } else {
        name = make_path(name);
        while (func_8011F508(&file, name) == 0) {
        }
    }
    while (func_8011D8D4(2, file.pos, 0) == 0) {
    }
    size = file.size;
    D_800BCF00_lastFileSize = size;
    n = (size + 3) & ~3;
    if (dst != 0) {
        buf = dst;
    } else {
        buf = heap_alloc(n + 4);
        if (buf == 0) {
            if (name != 0) {
                func_80118958(D_80100040_errFmt, name);
            }
            *(s16 *)0x801FFFFF = 0;
        }
    }
    rem = size % 0x800;
    if (size >= 0x800) {
        while (func_80120578(size / 0x800, buf, 0x80) == 0) {
        }
        while (func_80120714(0, result) > 0) {
        }
    }
    if (rem > 0) {
        if (size >= 0x800) {
            func_80120848(func_8012094C(file.pos) + size / 0x800, file.pos);
            while (func_8011D8D4(2, file.pos, 0) == 0) {
            }
        }
        while (func_80120578(1, sector, 0x80) == 0) {
        }
        while (func_80120714(1, result) > 0) {
        }
        func_80118638(sector, buf + (size - rem), rem + 1);
    }
    return buf;
}
