#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x6];
    s16 unk20;
    char pad22[0x16];
} Struct80090FEC_Item;

typedef struct Struct80090FEC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80090FEC;

extern Game D_800EC410;
extern void func_8009B658(s32, s32, s32, Struct80090FEC *);

s32 func_80090FEC(Struct80090FEC *arg0) {
    Struct80090FEC_Item *temp;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->unk20 = 0x1111;
    temp->unk18 = (temp->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    func_8009B658(arg0->unk8, arg0->unk4, arg0->unkA, arg0);
    return 0;
}
