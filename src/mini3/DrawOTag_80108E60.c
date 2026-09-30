#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x8];
    void (*unk08)(void *, s32, s32, s32);
    u8 unk0C[0x18 - 0xC];
    void *unk18;
} Struct80116440;

extern u8 D_8011644A;
extern void (*D_80116444)(void *, s32);
extern Struct80116440 *D_80116440;
extern u8 D_80100414[];

void DrawOTag_80108E60(s32 arg0) {
    if (D_8011644A >= 2) {
        D_80116444(&D_80100414, arg0);
    }
    D_80116440->unk08(D_80116440->unk18, arg0, 0, 0);
}
