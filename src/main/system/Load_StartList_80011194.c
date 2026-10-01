#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern void Cd_Flush_80012964(s32);
extern void Cd_ReadFile_800112E4(u16, s32);

// Starts loading a caller-supplied list of {file id, destination} entries
// (e.g. a module's own assets); finish it by polling Load_Poll_800116C0.
s32 Load_StartList_80011194(LoadEntry *list) {
    if (D_800E3950_cd.state & 0x10000) {
        D_800E3950_cd.state = 0x50000;
        Cd_Flush_80012964(0);
    }
    D_800E3950_cd.list = list;
    D_800E3950_cd.listIdx = 0;
    D_800E3950_cd.room = -1;
    Cd_ReadFile_800112E4(list->file, list->dest);
    return 0;
}
