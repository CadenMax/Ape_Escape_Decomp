#include "ctx.h"

extern void Effect_Spawn_80069918(s32, s16 *);

void Cutscene_CmdSpawnEffect_80138AEC(s32 cmd, s16 *args) {
    s16 *p = args;

    switch (args[0]) {
    case 0:
        Effect_Spawn_80069918(args[1] + 4, args + 2);
        break;
    case 1:
        Effect_Spawn_80069918(0x106, p + 2);
        break;
    case 2:
        break;
    }
}
