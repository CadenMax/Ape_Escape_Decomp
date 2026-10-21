#include "ctx.h"

extern u8 D_800A7CD8_room46Files[];
extern u8 D_800A7D00_room46FilesAlt[];
extern void *D_800A84C0_room46FilesPtr;

// Points D_800A84C0_room46FilesPtr at table D_800A7CD8_room46Files (which == 0) or D_800A7D00_room46FilesAlt. Called by Mechanism_PickRoom46FilesInit_8013D66C (bns 092000): 1 when Save_ProgressByte(8) == 5, else 0.
s32 Room_SetRoom46Files_80010CDC(s32 which) {
    if (which == 0) {
        D_800A84C0_room46FilesPtr = D_800A7CD8_room46Files;
    } else {
        D_800A84C0_room46FilesPtr = D_800A7D00_room46FilesAlt;
    }

    return 0;
}
