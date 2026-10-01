#include "ctx.h"
#include "cd.h"
#include "game.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x10];
} StructC;

extern Game D_800EC410_game;
extern RoomDef D_800A8290_rooms[];

extern s32 Load_StartsAtFirstFile_800115F4(s16, s16, RoomDef *);
extern void Cd_FilePos_80012C0C(StructC *arg0, u16 arg1);
extern void func_80025D84(StructC *arg0);

// CdPosToInt of the first file Load_SeekRoom would read for the given room (entry +0 when Load_StartsAtFirstFile_800115F4, else +8); the value is returned in v0 and Game_UpdateExit compares it with D_800E3950_cd.seekSector.
void Load_RoomStartSector_80010D04(s32 room) {
    StructC filePos;
    u16 file;
    LoadEntry *files;

    files = D_800A8290_rooms[room].files;
    if (Load_StartsAtFirstFile_800115F4(D_800EC410_game.room, room, &D_800A8290_rooms[room]) != 0) {
        file = files[0].file;
    } else {
        file = files[1].file;
    }
    Cd_FilePos_80012C0C(&filePos, file);
    func_80025D84(&filePos);
}
