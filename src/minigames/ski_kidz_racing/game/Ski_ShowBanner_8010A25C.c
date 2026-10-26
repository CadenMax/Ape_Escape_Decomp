#include "ctx.h"
#include "ski.h"

void Ski_ShowBanner_8010A25C(s32 msg, s16 time, s16 prio) {
    Ski_ShowMessage_80101A6C(0, (u8 *)msg, time, prio);
}
