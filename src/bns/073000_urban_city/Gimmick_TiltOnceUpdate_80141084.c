#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

typedef struct Sub {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x22];
} Sub;

extern struct BigThing {
    u8 pad0[0x8214];
    Sub *unk8214;
} D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32);
extern s16 TiltPanel_UpdateBox_80092404(Actor *, Sub *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_TiltOnceUpdate_80141084(Actor *a) {
    Sub *s;

    s = &D_800EC410_game.unk8214[a->unk4];

    if (a->unk2 == 1) {
        if (a->unk16 == 0) {
            Sound_PlaySE_800878D0(0xB8);
        }
        a->unk16 += a->unkE;
        if (a->unkA < a->unk16) {
            a->unk16 = a->unkA;
            a->unk2 = 2;
        }
    }
    s->unk10 = TiltPanel_UpdateBox_80092404(a, s);
    if (a->unkA / 2 >= a->unk16) {
        s->unk14 = 6;
    } else {
        s->unk14 = 0xE;
    }
    RoomModel_RotateByDir_80091CE4(7, a->unkC, a->unk16);
    return 0;
}
