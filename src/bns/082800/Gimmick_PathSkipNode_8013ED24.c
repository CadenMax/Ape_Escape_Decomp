#include "ctx.h"
#include "game.h"

typedef struct Frame {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Frame;

typedef struct Entity {
    u8 unk00[0x6];
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    u8 unk0C[0x16];
    s16 unk22;
    u8 unk24[0xE];
    s16 unk32;
} Entity;

extern Game D_800EC410_game;

s32 Gimmick_PathSkipNode_8013ED24(Entity *arg0) {
    Frame *frame;
    s16 next;

    if (arg0->unk22 < 0) {
        return 0;
    }
    frame = &((Frame *)D_800EC410_game.pathNodes)[arg0->unk22];
    arg0->unk06 = frame->unk6;
    arg0->unk08 = frame->unk8;
    arg0->unk0A = frame->unkA;
    next = ((Frame *)D_800EC410_game.pathNodes)[arg0->unk22].unkE;
    arg0->unk32 = arg0->unk32 + 1;
    arg0->unk22 = next;
    return 0;
}
