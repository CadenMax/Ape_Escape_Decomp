#include "ctx.h"

typedef struct AnimEntry {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} AnimEntry;

typedef struct AnimFile {
    /* 0x00 */ u8 pad00[0x8];
    /* 0x08 */ s32 unk08;
} AnimFile;

typedef struct AnimObj {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ void *unk18;
} AnimObj;

typedef struct GlobalBlk {
    /* 0x0000 */ u8 pad0000[0x824C];
    /* 0x824C */ AnimFile *unk824C;
} GlobalBlk;

extern GlobalBlk D_800EC410;
extern void *D_80142240[];
extern u16 *D_80142250[];

extern void func_80015BC0(AnimObj *, void *);

void func_8013D440(s32 arg0, AnimObj *arg1, void **arg2) {
    AnimFile *file;
    AnimEntry *table;
    u16 *ptr;
    void *next;

    file = D_800EC410.unk824C;
    D_80142240[arg0] = (u8 *)file + (table = (AnimEntry *)((u8 *)file + file->unk08))[arg0].unk18;
    D_80142250[arg0] = ptr = (u16 *)((u8 *)D_800EC410.unk824C + table[arg0].unk1C);
    next = (void *)((u8 *)ptr + 4);
    *arg2 = next;
    arg1->unk18 = (void *)((u8 *)next + (*ptr * 4));
    func_80015BC0(arg1, D_80142240[arg0]);
}
