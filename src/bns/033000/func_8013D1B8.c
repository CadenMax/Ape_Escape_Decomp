#include "ctx.h"

typedef struct Unk74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk74;

typedef struct Actor8013D1B8 {
    u8 pad[0x74];
    Unk74 *unk74;
    u8 pad2[0x3C];
    s32 unkB4;
} Actor8013D1B8;

extern s32 func_8005815C(Actor8013D1B8 *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

void func_8013D1B8(Actor8013D1B8 *arg0) {
    Unk74 *p;

    p = arg0->unk74;
    arg0->unkB4 = func_8005815C(arg0, 0x12C, p->unk0, p->unk2, p->unk4, 1, 0x202);
}
