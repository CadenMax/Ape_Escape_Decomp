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

void SpecterLand_DropItems_8013D2D0(Src *arg0) {
    Vec4s b;
    Vec4s a;

    func_800A3820(&a, 0, 8);
    a.x = arg0->unk0;
    a.y = arg0->unk4 - 0x32;
    a.z = arg0->unk8;
    b = a;
    Items_Drop_80083B78(1, &b, 3, 1);
    Items_Drop_80083B78(3, &b, 3, 0);
}
