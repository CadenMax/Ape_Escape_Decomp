#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 r0, g0, b0;
    u8 r1, g1, b1;
} ColorSet;

typedef struct {
    u8 pad0[0x85DC];
    u8 unk85DC;
    u8 pad85DD[0x85EC - 0x85DD];
    ColorSet *unk85EC;
} Obj;

extern void Banana_DancerSetArms_80104390(void *, u8, u8, u8, u8, u8, u8);

s32 Banana_GameCueStep_80105CDC(Obj *o) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Banana_DancerSetArms_80104390((u8 *)o + 0x234 + i * 0x250,
                      o->unk85EC[o->unk85DC].r0, o->unk85EC[o->unk85DC].g0, o->unk85EC[o->unk85DC].b0,
                      o->unk85EC[o->unk85DC].r1, o->unk85EC[o->unk85DC].g1, o->unk85EC[o->unk85DC].b1);
    }
    return o->unk85EC[o->unk85DC].unk0 * 24;
}
