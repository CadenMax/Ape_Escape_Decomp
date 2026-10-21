#include "ctx.h"

typedef struct Struct_800B4DF0 {
    s32 count;                          // entry count (the data's first word)
    s32 *items;                         // the entries after the count
} Struct_800B4DF0;

extern Struct_800B4DF0 D_800B4DF0_areaBoxes;

// Installs the room's area boxes (room-file section type 8, via Room_Enter): count and pointer in
// D_800B4DF0_areaBoxes. NULL clears it (Room_Enter first, and the results, briefing and new-gadget modules). Their only reader is Room_AreaMaskAt_8004628C, which ORs the flags
// of the boxes containing a point; no ground code reads them (runtime evidence/exp-v-m1-roomenter.json.gz).
void Room_SetAreaBoxes_800433A0(s32 *data) {
    s32 count;

    if (data == 0) {
        D_800B4DF0_areaBoxes.count = 0;
        return;
    }

    count = *data;
    D_800B4DF0_areaBoxes.items = data + 1;
    D_800B4DF0_areaBoxes.count = count;
}
