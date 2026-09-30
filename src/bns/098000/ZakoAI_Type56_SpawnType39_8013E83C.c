#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnType_80056BE4(s32 arg0, s32 arg1, s32 arg2);

void ZakoAI_Type56_SpawnType39_8013E83C(Zako *arg0) {
    Zako_SpawnType_80056BE4(0x39, 0, arg0->slot);
}
