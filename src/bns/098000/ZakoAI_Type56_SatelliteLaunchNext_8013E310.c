#include "ctx.h"

typedef struct Entry {
    u8 pad0[0x72];
    u8 unk72;
    u8 unk73;
    u8 pad74[0x9];
    u8 unk7D;
    u8 pad7E[0x6];
} Entry;

extern Entry D_80140A60_satellites[];
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140CF8_nextSatellite;

void ZakoAI_Type56_SatelliteLaunchNext_8013E310(s32 arg0) {
    s32 id;
    s32 idx;
    s32 last;
    s32 cnt;
    Entry *p;

    id = arg0 & 0xFF;
    idx = D_80140CF8_nextSatellite;
    last = D_80140CF4_satelliteCount - 1;
    if (id == last) {
        return;
    }
    if (id >= idx) {
        idx = id + 1;
    }
    cnt = last;
    while (id < cnt) {
        p = &D_80140A60_satellites[idx];
        if (p->unk73 != 0 && p->unk72 == 1) {
            p->unk7D = 0;
            return;
        }
        idx++;
        if (idx >= D_80140CF4_satelliteCount) {
            idx = id + 1;
        }
        cnt--;
    }
}
