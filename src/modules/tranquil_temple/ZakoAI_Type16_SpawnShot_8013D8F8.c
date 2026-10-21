#include "ctx.h"

typedef struct {
    s8 b[8];
} Bytes8;

typedef struct {
    Bytes8 pos;                         // position (x, y, z, pad)
    Bytes8 vel;                         // velocity per frame (x, y, z, pad)
    s8 timer;                           // frames left; 0 = free slot
    s8 unk11;
    s8 owner;                           // D_800E6A20_zako slot of the throwing zako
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
        D_8013F8B4_type16Shots[idx].timer = 0x14;
        D_8013F8B4_type16Shots[idx].pos = *pos;
        D_8013F8B4_type16Shots[idx].vel = *vel;
        D_8013F8B4_type16Shots[idx].owner = owner;
        return idx;
    }

    return -1;
}
