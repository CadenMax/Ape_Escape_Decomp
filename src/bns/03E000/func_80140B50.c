#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk00;
    s16 unk02;
    u16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10[4];
    u16 unk18;
    s16 unk1A[7];
    u16 unk28;
    s16 unk2A[7];
} Obj;

typedef struct Ent {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08[6];
    s16 unk14;
} Ent;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80140B50(Ent *arg0) {
    Obj *obj;
    s16 temp;
    u16 sum;

    obj = &D_800EC410.roomObjs[arg0->unk04];
    obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
    obj->unk28 = obj->unk04;
    if (arg0->unk14 == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
    } else {
        arg0->unk02 = 2;
        temp = obj->unk0A * 2;
        arg0->unk06 = temp;
        sum = obj->unk28 + temp;
        obj->unk04 = sum;
        if (obj->unk0E >= 0) {
            D_800B4E24[obj->unk0E].posZ = sum;
        }
    }
    return 0;
}
