#include "ctx.h"

typedef struct {
    u8 pos[4];
    u32 size;
    char name[16];
} CdFile;

extern char D_80118CB8[];
extern char D_8010003C[];
extern void func_80107910(char *, char *, ...);
extern s32 func_8010FD80(CdFile *, char *);
extern void func_8010DFDC(s32, u8 *, u8 *);
extern void func_80110D90(s32, void *, s32);
extern s32 func_80110E90(s32, u8 *);

void func_80101D78(char *name, void *dst, u32 size) {
    CdFile fp;
    char buf[128];
    s32 r;

    func_80107910(buf, D_80118CB8, D_8010003C, name);
    size &= ~0x7FF;
    do {
        while (func_8010FD80(&fp, buf) == 0) {
        }
        if (fp.size < size) {
            size = fp.size;
        }
        func_8010DFDC(2, fp.pos, 0);
        func_80110D90((size + 0x7FF) >> 11, dst, 0x80);
        while ((r = func_80110E90(1, 0)) > 0) {
        }
    } while (r < 0);
}
