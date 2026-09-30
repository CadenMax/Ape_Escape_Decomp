#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013D6B8;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    u8 unkB;
} Struct8013FAD0;

extern u16 D_800AE9D0_rand1;
extern Struct8013FAD0 D_8013FAD0_debris[];
extern s16 Ground_GetHeight_80043420(s16, s16, s16);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void Gimmick_DebrisSpawn_8013D028(Struct8013D6B8 *pos, s32 count) {
    u16 x;
    u16 y;
    u16 z;
    s16 groundY;
    s32 i;

    x = pos->unk0;
    y = pos->unk2;
    z = pos->unk4;
    groundY = Ground_GetHeight_80043420(pos->unk0, pos->unk2, pos->unk4);

    for (i = 15; i >= 0; i--) {
        if (D_8013FAD0_debris[i].unkB == 0) {
            D_8013FAD0_debris[i].unkB = ((RAND() >> 8) & 0x1F) + 0x28;
            D_8013FAD0_debris[i].unk6 = groundY;
            D_8013FAD0_debris[i].unk0 = x + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].unk2 = y - (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].unk4 = z + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].unk8 = ((s32) (RAND() >> 8) - 0x80) / 8;
            D_8013FAD0_debris[i].unk9 = -((RAND() >> 8) & 0x1F) - 0x18;
            D_8013FAD0_debris[i].unkA = ((s32) (RAND() >> 8) - 0x80) / 8;
            if (--count == 0) {
                break;
            }
        }
    }
}
