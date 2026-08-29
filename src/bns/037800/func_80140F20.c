#include "ctx.h"

typedef struct {
    short x;
    short y;
    short z;
    short pad;
} Vec3s;

typedef struct {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Obj;

extern void *func_800A3820(void *dst, int c, int n);
extern void func_8006B37C(Vec3s *v);

void func_80140F20(Obj *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    sp10 = sp18;
    func_8006B37C(&sp10);
}
