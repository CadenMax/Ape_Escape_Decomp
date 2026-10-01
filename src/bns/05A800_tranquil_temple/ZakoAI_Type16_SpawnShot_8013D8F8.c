#include "ctx.h"

typedef struct {
    s8 b[8];
} Bytes8;

typedef struct {
    Bytes8 unk0;
    Bytes8 unk8;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Entry;

extern Entry *D_8013F8B4_type16Shots;
extern s32 ZakoAI_Type16_FindFreeShot_8013D8A4(void);

s32 ZakoAI_Type16_SpawnShot_8013D8F8(s32 slot, Bytes8 *pos, Bytes8 *vel) {
    s32 idx;
    s8 owner;

    owner = (s8)slot;
    idx = ZakoAI_Type16_FindFreeShot_8013D8A4();
    if (idx != -1) {
        D_8013F8B4_type16Shots[idx].unk10 = 0x14;
        D_8013F8B4_type16Shots[idx].unk0 = *pos;
        D_8013F8B4_type16Shots[idx].unk8 = *vel;
        D_8013F8B4_type16Shots[idx].unk12 = owner;
        return idx;
    }
    return -1;
}
