#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern void Load_HandleFile_80011970(s16, s32);
extern void Cd_ReadFile_800112E4(u16, s32);

// Polled every frame during a load: when the CD is idle it finishes the entry
// that arrived (Load_HandleFile_80011970) and starts the next one. Returns -1 once the list
// is done, else 0, so callers loop on `Load_Poll() >= 0` or `== 0` while
// calling Cd_Manage, or test `< 0` / `!= 0` once per frame.
s32 Load_Poll_800116C0(void) {
    LoadEntry *e;
    LoadEntry *e2;

    if (D_800E3950_cd.state == 0) {
        e = (LoadEntry *)((D_800E3950_cd.listIdx * 8) + (u32)D_800E3950_cd.list);
        Load_HandleFile_80011970(e->kind, e->dest);
        e2 = (LoadEntry *)((++D_800E3950_cd.listIdx * 8) + (u32)D_800E3950_cd.list);
        if (e2->kind < 0) {
            D_800E3950_cd.loadEnd = D_800E3950_cd.readPtr;
            return -1;
        }

        Cd_ReadFile_800112E4(e2->file, e2->dest);
    }

    return 0;
}
