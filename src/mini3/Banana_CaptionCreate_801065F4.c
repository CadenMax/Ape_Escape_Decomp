#include "ctx.h"

typedef struct Struct801065F4 {
    char unk0[0x2C54];
    s32 unk2C54;
    char unk2C58[0x6];
    s8 unk2C5E;
    char unk2C5F[0x5];
    void *unk2C64;
} Struct801065F4;

extern s32 D_80100198_captionVtable;

Struct801065F4 *Banana_CaptionCreate_801065F4(Struct801065F4 *arg0) {
    arg0->unk2C64 = &D_80100198_captionVtable;
    arg0->unk2C54 = 0;
    arg0->unk2C5E = 0;
    return arg0;
}
