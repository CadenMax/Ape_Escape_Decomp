#include "ctx.h"
#include "game.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} StructA;

typedef struct {
    StructA *unk0;
    u32 unk4;
} StructB;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x10];
} StructC;

extern Game D_800EC410_game;
extern StructB D_800A8290_rooms[];

extern s32 Load_StartsAtFirstFile_800115F4(s16, s16, StructB *);
extern void Cd_FilePos_80012C0C(StructC *arg0, u16 arg1);
extern void func_80025D84(StructC *arg0);

// // CdPosToInt of the first file Load_SeekRoom would read for room arg0 (entry +0 when func_800115F4, else +8); the value is returned in v0 and Game_UpdateExit compares it with D_800E3950_cd.unk10.
void Load_RoomStartSector_80010D04(s32 arg0) {
    StructC sp10;
    u16 var;
    StructA *s;

    s = D_800A8290_rooms[arg0].unk0;
    if (Load_StartsAtFirstFile_800115F4(D_800EC410_game.room, arg0, &D_800A8290_rooms[arg0]) != 0) {
        var = s->unk0;
    } else {
        var = s->unk8;
    }
    Cd_FilePos_80012C0C(&sp10, var);
    func_80025D84(&sp10);
}
