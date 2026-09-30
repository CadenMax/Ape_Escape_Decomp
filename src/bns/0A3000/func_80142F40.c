#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk80142F40Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Unk80142F40Arg;

extern Game D_800EC410;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_80142F40(Unk80142F40Arg *arg0) {
    RoomObj *entry;

    entry = &D_800EC410.roomObjs[arg0->unk04];
    entry->flags |= 0x8000;
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        arg0->unk02 = 0;
    } else {
        arg0->unk02 = 3;
    }
    return 0;
}
