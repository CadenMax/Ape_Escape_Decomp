#include "ctx.h"
#include "cd.h"

typedef struct {
    LoadEntry *unk0;
    s32 unk4;
} Struct800A8290;

extern LoadEntry D_800A7200_loadTables[];
extern Struct800A8290 D_800A8290_rooms[];
extern CdManager D_800E3950_cd;
extern s32 D_800E3978;

extern void Cd_ReadFile_800112E4(u16, s32);

// Starts loading a predefined file list: kind 0 -> D_800A7200_loadTables[n], kind 1 -> the
// list for room n (D_800A8290_rooms[n]). Each entry is {file id, destination}; the
// load then proceeds through Load_Poll_800116C0.
s32 Load_StartTable_80011104(s32 kind, s32 n) {
    LoadEntry *p;
    u16 file;
    s32 dest;

    if (kind == 0) {
        p = D_800A7200_loadTables;
        file = p[n].file;
        dest = p[n].dest;
        D_800E3950_cd.list = p;
        D_800E3950_cd.listIdx = n;
        D_800E3950_cd.room = -1;
    } else {
        p = D_800A8290_rooms[n].unk0;
        file = p->file;
        dest = p->dest;
        D_800E3950_cd.list = p;
        D_800E3950_cd.listIdx = 0;
        D_800E3950_cd.room = n;
    }
    D_800E3978 = 0;
    Cd_ReadFile_800112E4(file, dest);
    return 0;
}
