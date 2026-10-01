#include "ctx.h"

typedef struct S16E88_inner {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
} S16E88_inner;

typedef struct S16E88 {
    S16E88_inner *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u16 unk18;
    u16 unk1A;
} S16E88;

void RoomModel_StepFrame_80016E88(S16E88 *rm) {
    S16E88_inner *inner;
    u16 *ptr;
    u16 frame;
    u16 flags;
    u32 next;

    inner = rm->unk0;
    frame = rm->unk18;
    flags = rm->unk1A;
    ptr = (u16 *)((u8 *)inner + inner->unkC * 4);
    next = frame + 1;
    if (!(flags & 1)) {
        if (*ptr < next) {
            next = 1;
            if (flags & 2) {
                next = frame;
            }
        }
        rm->unk18 = next;
    }
}
