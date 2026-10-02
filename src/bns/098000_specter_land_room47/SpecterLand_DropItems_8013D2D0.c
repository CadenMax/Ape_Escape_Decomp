#include "ctx.h"

typedef struct {
    u16 x;                              // low half of the caller's s32 posX
    u16 unk2;
    u16 y;                              // low half of the caller's s32 posY
    u16 unk6;
    u16 z;                              // low half of the caller's s32 posZ
} Src;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern void func_800A3820(void *, int, int);
extern void Items_Drop_80083B78(int, void *, int, int);

void SpecterLand_DropItems_8013D2D0(Src *src) {
    Vec4s dropPos;
    Vec4s pos;

    func_800A3820(&pos, 0, 8);
    pos.x = src->x;
    pos.y = src->y - 0x32;
    pos.z = src->z;
    dropPos = pos;
    Items_Drop_80083B78(1, &dropPos, 3, 1);
    Items_Drop_80083B78(3, &dropPos, 3, 0);
}
