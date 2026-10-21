#include "ctx.h"
typedef struct { s16 v[3]; } Tbl3;
typedef struct { u8 pad0[0x5DA]; u16 loop; u8 pad5DC[0x5E6 - 0x5DC]; s16 sum; u8 pad5E8[2]; u8 level; } Hi; // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
extern Tbl3 D_80118CDC_levelThresholds;
void Banana_GameCheckLevelUp_80105504(u8 *o) {
    Hi *h = (Hi *)(o + 0x8000);
    Tbl3 t = D_80118CDC_levelThresholds;
    s16 (*v)[3] = &t.v;

    if (h->level >= 3) { h->loop++; h->level = 0; h->sum = 0; }
    else if ((*v)[h->level] < h->sum) { h->level++; }
}
