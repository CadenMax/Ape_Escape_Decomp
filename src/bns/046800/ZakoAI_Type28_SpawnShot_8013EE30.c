#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
    s32 unk10;
} Entry;

extern Entry D_80141758_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_8013EDF4(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type28_SpawnShot_8013EE30(Zako *actor, s32 arg1, s16 arg2) {
    Entry *e;
    s32 idx;
    s16 sn;
    s16 cs;

    idx = ZakoAI_Type28_FindFreeShot_8013EDF4();
    if (idx != -1) {
        e = &D_80141758_type28Shots[idx];
        sn = func_8002FC40(actor->heading);
        cs = func_8002FB70(actor->heading);
        e->unk0 = actor->posX + ((sn * arg2) >> 12);
        e->unk2 = actor->posY - arg1;
        e->unk4 = actor->posZ + ((cs * arg2) >> 12);
        e->unk6 = sn / 48;
        e->unkA = cs / 48;
        e->unk8 = -0x28;
        e->unkC = e->unkC + 1;
        e->unkE = actor->slot;
    }
}
