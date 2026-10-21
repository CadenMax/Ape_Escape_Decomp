#include "ctx.h"

typedef struct Unk800DFEC0 {
    u8 states[0x18];                    // monkey state bytes of one room
} Unk800DFEC0;

extern u16 D_800E00A0_roomMonkeyCounts[];
extern Unk800DFEC0 D_800DFEC0_stageMonkeyStates[];
extern u8 D_800DFD30_stageStatus[];

extern s32 Room_Stage_80010CC0(s32);
extern s32 Stage_FirstRoom_8009772C(s32);

Unk800DFEC0 *Room_MonkeyStates_80097F68(s32 room, s32 *out) {
    s32 idx;

    if (Room_Stage_80010CC0(room) == 0x20) {
        return 0;
    }

    if (Room_Stage_80010CC0(room) == 0x1F) {
        return 0;
    }

    if (Room_Stage_80010CC0(room) == 0x18) {
        return 0;
    }

    idx = room - Stage_FirstRoom_8009772C(Room_Stage_80010CC0(room));
    *out = D_800E00A0_roomMonkeyCounts[idx];
    return &D_800DFEC0_stageMonkeyStates[idx];
}

s32 func_8009800C(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (i != 0 && i != 7 && i != 14 && i != 18 && i != 19 && i != 23) {
            if (D_800DFD30_stageStatus[i] != 2) {
                return 0;
            }
        }
    }

    return 1;
}
