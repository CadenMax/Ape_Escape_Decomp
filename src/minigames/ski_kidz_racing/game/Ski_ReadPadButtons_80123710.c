#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x1E];
} Ent;

extern s16 D_800BCFC0_padState[2];
extern Ent D_80179BD0_padBufs[];

s32 Ski_ReadPadButtons_80123710(s32 idx) {
    idx &= 1;
    if (D_800BCFC0_padState[idx] != 2) {
        return 0;
    }
    return ~((D_80179BD0_padBufs[idx].unk2 << 8) | D_80179BD0_padBufs[idx].unk3);
}
