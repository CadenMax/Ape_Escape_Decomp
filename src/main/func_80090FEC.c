#include "ctx.h"
#include "game.h"
#include "roomobj.h"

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
    RoomObj *temp;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->areaMask = 0x1111;
    temp->flags = (temp->flags & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    func_8009B658(arg0->unk8, arg0->unk4, arg0->unkA, arg0);
    return 0;
}
