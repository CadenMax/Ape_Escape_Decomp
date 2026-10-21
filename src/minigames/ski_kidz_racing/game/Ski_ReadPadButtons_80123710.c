#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 buttonsHi;                       // PadInitDirect buffer byte 2, the first button byte (active low); Ski_ReadPadButtons returns it inverted in bits 8-15
    u8 buttonsLo;                       // PadInitDirect buffer byte 3, the second button byte (active low); returned inverted in bits 0-7
    u8 pad4[0x1E];
} Ent;

extern s16 D_801404F8_padState[2];
extern Ent D_80179BD0_padBufs[];

s32 Ski_ReadPadButtons_80123710(s32 idx) {
    idx &= 1;
    if (D_801404F8_padState[idx] != 2) {
        return 0;
    }

    return ~((D_80179BD0_padBufs[idx].buttonsHi << 8) | D_80179BD0_padBufs[idx].buttonsLo);
}
