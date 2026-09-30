#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} Unk80142F40Entry;

typedef struct Unk80142F40Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Unk80142F40Arg;

extern Game D_800EC410;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_80142F40(Unk80142F40Arg *arg0) {
    Unk80142F40Entry *entry;

    entry = &D_800EC410.roomObjs[arg0->unk04];
    entry->unk18 |= 0x8000;
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        arg0->unk02 = 0;
    } else {
        arg0->unk02 = 3;
    }
    return 0;
}
