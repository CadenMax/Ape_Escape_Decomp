#include "ctx.h"

typedef struct S16E88_inner {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 tblofs;                         // word offset of the frame table (its first u16 is the frame count)
} S16E88_inner;

typedef struct S16E88 {
    S16E88_inner *model;                // RoomModel.model (include/roommodel.h:10)
    s32 colors;                         // RoomModel.colors (include/roommodel.h:11)
    s32 prims;                          // RoomModel.prims (include/roommodel.h:12)
    s32 verts;                          // RoomModel.verts (include/roommodel.h:13)
    s32 unk10;
    s32 unk14;
    u16 frame;                          // RoomModel.frame (include/roommodel.h:18)
    u16 animFlags;                      // RoomModel.animFlags (include/roommodel.h:19)
} S16E88;

void RoomModel_StepFrame_80016E88(S16E88 *rm) {
    S16E88_inner *inner;
    u16 *ptr;
    u16 frame;
    u16 flags;
    u32 next;

    inner = rm->model;
    frame = rm->frame;
    flags = rm->animFlags;
    ptr = (u16 *)((u8 *)inner + inner->tblofs * 4);
    next = frame + 1;

    if (!(flags & 1)) {
        if (*ptr < next) {
            next = 1;

            if (flags & 2) {
                next = frame;
            }
        }

        rm->frame = next;
    }
}
