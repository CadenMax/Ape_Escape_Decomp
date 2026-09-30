#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    s16 unk2;
    s32 unk4;
} Entry;

typedef struct Struct800E3950 {
    s32 unk00;
    char pad04[0x18];
    u32 unk1C;
    s32 unk20;
    char pad24[0x28];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
} Struct800E3950;

extern Struct800E3950 D_800E3950_cd;
extern void Load_HandleFile_80011970(s16, s32);
extern void Cd_ReadFile_800112E4(u16, s32);

// Polled every frame during a load: when the CD is idle it finishes the entry
// that arrived (Load_HandleFile_80011970) and starts the next one. Returns -1 once the list
// is done, else 0, so callers loop on `Load_Poll() >= 0` or `== 0` while
// calling Cd_Manage.
s32 Load_Poll_800116C0(void) {
    Entry *e;
    Entry *e2;

    if (D_800E3950_cd.unk00 == 0) {
        e = (Entry *)((D_800E3950_cd.unk20 * 8) + D_800E3950_cd.unk1C);
        Load_HandleFile_80011970(e->unk2, e->unk4);
        e2 = (Entry *)((++D_800E3950_cd.unk20 * 8) + D_800E3950_cd.unk1C);
        if (e2->unk2 < 0) {
            D_800E3950_cd.unk54 = D_800E3950_cd.unk4C;
            return -1;
        }
        Cd_ReadFile_800112E4(e2->unk0, e2->unk4);
    }
    return 0;
}
