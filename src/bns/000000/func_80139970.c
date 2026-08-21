#include "ctx.h"

typedef struct Entry {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Entry;

extern Entry *D_8013C5D0;

u8 func_80139970(s32 arg0) {
    return D_8013C5D0[arg0].unk3;
}
