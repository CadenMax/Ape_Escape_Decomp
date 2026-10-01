#include "ctx.h"

typedef struct Struct_800B4DF0 {
    s32 count;                          // entry count (the data's first word)
    s32 *items;                         // the entries after the count
} Struct_800B4DF0;

extern Struct_800B4DF0 D_800B4DF0_ground;

// Installs the room's ground data (room-file section type 8, via Room_Enter):
// count and pointer in D_800B4DF0_ground. NULL clears it.
void Ground_SetData_800433A0(s32 *data) {
    s32 count;

    if (data == 0) {
        D_800B4DF0_ground.count = 0;
        return;
    }
    count = *data;
    D_800B4DF0_ground.items = data + 1;
    D_800B4DF0_ground.count = count;
}
