#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_8014277C(Arg *arg0) {
    RoomObj *temp;

    if (Save_ProgressByte_8009648C(5) == 5) {
        temp = &D_800EC410.roomObjs[arg0->unk4];
        temp->flags |= 0x8000;
        if (temp->model >= 0) {
            D_800B4E24[temp->model].areaMask = 0;
        }
    }
    return 0;
}
