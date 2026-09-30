#include "ctx.h"
#include "roommodel.h"

typedef struct Unk38 {
    u16 unk0;
    u8 pad2[0xC];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x1E];
} Unk38;

typedef struct Arg0 {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
} Arg0;

extern struct UnkBig {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0xE4];
    Unk38 *unk8214;
} D_800EC410_game;

extern u16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

// // D_800AFB04_poweredRideFlag is set by Gimmick_PoweredRide in room 0x52. Story byte 13 == 5 is the same test the room 0x4E/0x4F/0x55 gimmicks use.
s32 Gimmick_ShowByFlagInit_80142ACC(Arg0 *self) {
    s16 flag;
    Unk38 *obj;

    if (D_800EC410_game.unk812E == 0x50) {
        flag = D_800AFB04_poweredRideFlag;
    } else {
        flag = Save_ProgressByte_8009648C(13) == 5;
    }
    obj = &D_800EC410_game.unk8214[self->unk4];
    if (self->unk8 == 0) {
        if (flag != 1) {
            obj->unk18 |= 0x8000;
            if (obj->unkE >= 0) {
                D_800B4E24_roomModels[obj->unkE].areaMask = 0;
            }
        }
        return 0;
    } else if (self->unk8 == 1) {
        if (flag != 0) {
            obj->unk18 |= 0x8000;
            if (obj->unkE >= 0) {
                D_800B4E24_roomModels[obj->unkE].areaMask = 0;
            }
        }
        return 0;
    } else if (flag == 1) {
        if (self->unkA != 0) {
            obj->unk0 += (u16)self->unkA;
            D_800B4E24_roomModels[obj->unkE].posX += (u16)self->unkA;
        }
    }
    return 0;
}
