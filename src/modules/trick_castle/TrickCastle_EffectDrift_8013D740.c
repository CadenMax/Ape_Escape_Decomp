#include "ctx.h"

typedef struct Unk8013D740 {
    u16 x;                              // position, passed to Effect_Spawn(0x2B)
    u16 y;                              // see x
    u16 z;                              // see x
    u16 unk6;
    u16 moveX;                          // added to x per frame
    u16 moveY;                          // added to y per frame
    u16 moveZ;                          // added to z per frame
} Unk8013D740;

extern void Effect_Spawn_80069918(s32, Unk8013D740 *);

void TrickCastle_EffectDrift_8013D740(Unk8013D740 *fx) {
    fx->x = fx->x + fx->moveX;
    fx->y = fx->y + fx->moveY;
    fx->z = fx->z + fx->moveZ;
    Effect_Spawn_80069918(0x2B, fx);
}
