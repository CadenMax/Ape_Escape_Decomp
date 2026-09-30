#include "ctx.h"
#include "cd.h"
#include "game.h"

typedef struct {
    s32 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    LoadEntry *unk0;
    s32 unk4;
} StructEntry;

extern CdManager D_800E3950_cd;
extern StructEntry D_800A8290_rooms[];
extern Game D_800EC410_game;

extern s32 Load_StartsAtFirstFile_800115F4(s16, s16);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern s32 func_80025D84(Struct10 *arg0);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

s32 Load_SeekRoom_800114D8(s32 room) {
    Struct10 filePos;
    u8 mode;
    LoadEntry *files;
    Game *c;
    CdManager *cd;

    c = &D_800EC410_game;
    cd = &D_800E3950_cd;
    files = D_800A8290_rooms[room].unk0;
    cd->room = room;
    cd->list = files;
    if (Load_StartsAtFirstFile_800115F4(c->room, (s16)room) != 0) {
        cd->listIdx = 0;
        Cd_FilePos_80012C0C(&filePos, files[0].file);
    } else {
        cd->listIdx = 1;
        Cd_FilePos_80012C0C(&filePos, files[1].file);
    }
    mode = 0x80;
    D_800E3950_cd.seekPos = func_80025D84(&filePos);
    Cd_Queue_80012360(0xE, &mode, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(2, &filePos, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(1, 0, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(0x15, 0, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(1, 0, D_800E3950_cd.result, 0);
    return 0;
}
