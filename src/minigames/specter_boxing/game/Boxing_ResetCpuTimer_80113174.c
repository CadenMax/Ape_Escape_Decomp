#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

void Boxing_ResetCpuTimer_80113174(Boxer *o, s32 unused) {
    o->cpuTimer = o->cpuParams->timerReload;
}
