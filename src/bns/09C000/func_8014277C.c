#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct RoomObj {
    /* 0x00 */ u8 unk0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 unk10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 unk1A[0x1E];
} Item;

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_8014277C(Arg *arg0) {
    Item *temp;

    if (Save_ProgressByte_8009648C(5) == 5) {
        temp = &D_800EC410.roomObjs[arg0->unk4];
        temp->unk18 |= 0x8000;
        if (temp->unkE >= 0) {
            D_800B4E24[temp->unkE].areaMask = 0;
        }
    }
    return 0;
}
