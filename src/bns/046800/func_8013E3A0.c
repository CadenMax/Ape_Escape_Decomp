#include "ctx.h"

typedef struct AnimFrame {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimFrame;

typedef struct Actor {
    /* 0x00 */ u8 pad0[0x5C];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ s8 unk80;
    /* 0x81 */ u8 pad81[0x88 - 0x81];
    /* 0x88 */ AnimFrame *unk88;
    /* 0x8C */ u8 pad8C[0x94 - 0x8C];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ u8 pad9A[0xA8 - 0x9A];
    /* 0xA8 */ s16 unkA8;
} Actor;

void func_8013E3A0(Actor *actor) {
    actor->unk80 = 3;
    actor->unk7F = 1;
    actor->unk5C = actor->unk88[1].unk0;
    actor->unkA8 = 0x14;
    actor->unk98 = 0;
    actor->unk96 = 0;
    actor->unk94 = 0;
    actor->unk5C = actor->unk88[actor->unk7F].unk0 + 0xA;
}
