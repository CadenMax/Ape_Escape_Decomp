#include "ctx.h"

extern void Effect_Spawn_80069918(s32, s16 *);

void Cutscene_CmdSpawnEffect_80138AEC(s32 arg0, s16 *arg1) {
    s16 *p = arg1;

    switch (arg1[0]) {
    case 0:
        Effect_Spawn_80069918(arg1[1] + 4, arg1 + 2);
        break;
    case 1:
        Effect_Spawn_80069918(0x106, p + 2);
        break;
    case 2:
        break;
    }
}
