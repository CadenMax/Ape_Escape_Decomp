#include "ctx.h"
#include "boxer.h"

void Boxing_ResetCpuTimer_80113174(Boxer *o) {
    o->cpuTimer = o->cpuParams->timerReload;
}
