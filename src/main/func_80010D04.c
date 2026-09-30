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

extern Game D_800EC410;
extern StructB D_800A8290_rooms[];

extern s32 func_800115F4(s16, s16, StructB *);
extern void Cd_FilePos_80012C0C(StructC *arg0, u16 arg1);
extern void func_80025D84(StructC *arg0);

// // Looks up the CD position of room arg0's file (normal, or the alternate +8 entry when func_800115F4 says so) and converts it with CdPosToInt, discarding the result. Only caller func_8005D8C0.
void func_80010D04(s32 arg0) {
    StructC sp10;
    u16 var;
    StructA *s;

    s = D_800A8290_rooms[arg0].unk0;
    if (func_800115F4(D_800EC410.room, arg0, &D_800A8290_rooms[arg0]) != 0) {
        var = s->unk0;
    } else {
        var = s->unk8;
    }
    Cd_FilePos_80012C0C(&sp10, var);
    func_80025D84(&sp10);
}
