#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;

s32 Cd_InitManager_800110B0(void) {
    D_800E3950_cd.state = 0x50000;
    D_800E3950_cd.exitPending = -1;
    D_800E3950_cd.seekSector = -1;
    D_800E3950_cd.exitZone = -1;
    D_800E3950_cd.room = -1;
    D_800E3950_cd.loadPhase = 0;
    D_800E3950_cd.exitDest = 0;
    D_800E3950_cd.list = 0;
    D_800E3950_cd.listIdx = 0;
    D_800E3950_cd.tail = 0;
    D_800E3950_cd.head = 0;
    D_800E3950_cd.ticks = 0;
    D_800E3950_cd.wait = 0;
    D_800E3950_cd.mode = 0x80;
    return 0;
}
