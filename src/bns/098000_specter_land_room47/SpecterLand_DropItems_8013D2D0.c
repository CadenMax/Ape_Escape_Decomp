#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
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
    pos.x = src->unk0;
    pos.y = src->unk4 - 0x32;
    pos.z = src->unk8;
    dropPos = pos;
    Items_Drop_80083B78(1, &dropPos, 3, 1);
    Items_Drop_80083B78(3, &dropPos, 3, 0);
}
