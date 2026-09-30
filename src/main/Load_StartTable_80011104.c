#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s32 unk4;
} Struct800A7200;

typedef struct {
    Struct800A7200 *unk0;
    s32 unk4;
} Struct800A8290;

typedef struct {
    u8 pad[0x1C];
    Struct800A7200 *unk1C;
    s32 unk20;
    s32 unk24;
} Struct800E3950;

extern Struct800A7200 D_800A7200_loadTables[];
extern Struct800A8290 D_800A8290_rooms[];
extern Struct800E3950 D_800E3950_cd;
extern s32 D_800E3978;

extern void Cd_ReadFile_800112E4(u16, s32);

// Starts loading a predefined file list: kind 0 -> D_800A7200_loadTables[n], kind 1 -> the
// list for room n (D_800A8290_rooms[n]). Each entry is {file id, destination}; the
// load then proceeds through Load_Poll_800116C0.
s32 Load_StartTable_80011104(s32 kind, s32 n) {
    Struct800A7200 *p;
    u16 file;
    s32 dest;

    if (kind == 0) {
        p = D_800A7200_loadTables;
        file = p[n].unk0;
        dest = p[n].unk4;
        D_800E3950_cd.unk1C = p;
        D_800E3950_cd.unk20 = n;
        D_800E3950_cd.unk24 = -1;
    } else {
        p = D_800A8290_rooms[n].unk0;
        file = p->unk0;
        dest = p->unk4;
        D_800E3950_cd.unk1C = p;
        D_800E3950_cd.unk20 = 0;
        D_800E3950_cd.unk24 = n;
    }
    D_800E3978 = 0;
    Cd_ReadFile_800112E4(file, dest);
    return 0;
}
