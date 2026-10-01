#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern u8 D_80141B00_type3DEmergeRings[];

extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, int, int, int);
extern void Effect_Spawn_80069918(int, Vec3s *);

void ZakoAI_Type3D_EmergeDust_8013D3BC(s16 x, s16 y, s16 z) {
    Vec3s pos;
    s16 by;
    int i;

    by = Ground_GetHeight_80043420(x, y, z) - 0x10;
    pos.x = x;
    pos.y = by;
    pos.z = z;
    Effect_SpawnRings_800702E4(&pos, D_80141B00_type3DEmergeRings, 1, 4, 0);
    for (i = 0x18; i >= 0; i--) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.x = x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.y = by + (D_800AE9D0_rand1 >> 0xB);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.z = z + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
        Effect_Spawn_80069918(0x16, &pos);
    }
}
