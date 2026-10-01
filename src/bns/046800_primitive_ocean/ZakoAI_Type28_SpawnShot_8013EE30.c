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

void ZakoAI_Type28_SpawnShot_8013EE30(Zako *z, s32 height, s16 dist) {
    Entry *shot;
    s32 slot;
    s16 sn;
    s16 cs;

    slot = ZakoAI_Type28_FindFreeShot_8013EDF4();
    if (slot != -1) {
        shot = &D_80141758_type28Shots[slot];
        sn = func_8002FC40(z->heading);
        cs = func_8002FB70(z->heading);
        shot->unk0 = z->posX + ((sn * dist) >> 12);
        shot->unk2 = z->posY - height;
        shot->unk4 = z->posZ + ((cs * dist) >> 12);
        shot->unk6 = sn / 48;
        shot->unkA = cs / 48;
        shot->unk8 = -0x28;
        shot->unkC = shot->unkC + 1;
        shot->unkE = z->slot;
    }
}
