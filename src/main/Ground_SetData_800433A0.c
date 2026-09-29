#include "ctx.h"

typedef struct Struct_800B4DF0 {
    s32 unk0;
    s32 *unk4;
} Struct_800B4DF0;

extern Struct_800B4DF0 D_800B4DF0_ground;

// Installs the room's ground data (room-file section type 8, via Room_Enter):
// count and pointer in D_800B4DF0_ground. NULL clears it.
void Ground_SetData_800433A0(s32 *arg0) {
    s32 temp;

    if (arg0 == 0) {
        D_800B4DF0_ground.unk0 = 0;
        return;
    }
    temp = *arg0;
    D_800B4DF0_ground.unk4 = arg0 + 1;
    D_800B4DF0_ground.unk0 = temp;
}
