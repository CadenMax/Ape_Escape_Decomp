#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SubEntry;

extern void ZakoAI_Type0A_Clamp_8013D968(s32 *, s32, s32);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);

s32 ZakoAI_Type0A_MoveToPathPoint_8013DBAC(Zako *arg0, s16 arg1) {
    s32 sp10;
    SubEntry *temp_s0;

    temp_s0 = (SubEntry *)arg0->path + arg0->pathIdx;
    sp10 = temp_s0->unk2 - arg0->posY;
    ZakoAI_Type0A_Clamp_8013D968(&sp10, 0xA, -0xA);
    arg0->velY = (s16) sp10;
    return Zako_WalkToXZ_80055AC0(arg0, temp_s0->unk0, temp_s0->unk4, arg1) != 0;
}
