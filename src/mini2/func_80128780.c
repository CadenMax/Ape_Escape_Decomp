#include "ctx.h"

typedef struct Unk8016ED00Sub {
    char unk0[0x10];
    s32 unk10;
} Unk8016ED00Sub;

typedef struct Unk8016ED00 {
    s32 unk0;
    Unk8016ED00Sub *unk4;
    s32 unk8;
} Unk8016ED00;

typedef struct Unk8016F3F8 {
    char unk0[0x18];
    s32 unk18;
    char unk1C[0x4];
    u8 unk20;
    char unk21[0x3];
    u8 unk24;
    u8 unk25;
    char unk26[0xBE];
    u8 unkE4;
    char unkE5[0x3B];
} Unk8016F3F8;

extern Unk8016F3F8 D_8016F3F8[];
extern Unk8016ED00 D_8016ED00[];
extern Unk8016ED00Sub *D_8016F3F0;

void func_80128780(s16 arg0) {
    Unk8016F3F8 *p;
    Unk8016ED00Sub *ptr;
    u8 mode;
    s32 tmp;

    p = D_8016F3F8;
    p = &p[arg0];
    ptr = D_8016ED00[p->unk20].unk4;
    D_8016F3F0 = ptr;
    mode = p->unk24;
    if (mode == 1) {
        if (ptr->unk10 != -1) {
            tmp = D_8016ED00[p->unk20].unk0;
            if (tmp == mode) {
                p->unk25 = tmp;
                p->unkE4 = 0;
            }
        }
    }
    p->unk18 = 0;
}
