#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 unk18;
    u8 pad19[0x7];
    s32 unk20;
    Vec unk24;
    s32 unk2C;
} Entry;

extern Entry D_8013FB90_beams[];

void ZakoAI_Type6C_FireBeam_8013DC60(s32 arg0, Vec *arg1, s32 arg2, s32 arg3) {
    s32 i;
    Entry *entry = D_8013FB90_beams;

    for (i = 3; i >= 0; i--, entry++) {
        if (entry->unk18 == 0) {
            entry->unk18 = 1;
            entry->unk20 = arg0;
            entry->unk24 = *arg1;
            entry->unk14 = arg2;
            entry->unk2C = arg3;
            return;
        }
    }
}
