#include "ctx.h"

typedef struct Unk80141B38 {
    s16 dx;                             // x of the push area's per-frame move (RoomObjKind09_AreaPush dx = unk2A * unk1C); -3 = none, DrawSnow resets it every frame; DrawSnow adds it x4 (clamped +-0x40) to every flake's x
    s16 dz;                             // z of the push area's per-frame move (AreaPush dz = unk2E * unk1C); -3 = none (see dx)
} Unk80141B38;

extern Unk80141B38 D_80141B38_snowWind;

void FrozenOcean_SetSnowWind_8013FC18(s16 arg0, s16 arg1) {
    D_80141B38_snowWind.dx = arg0;
    D_80141B38_snowWind.dz = arg1;
}
