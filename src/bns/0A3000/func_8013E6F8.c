#include "ctx.h"

typedef struct {
    s16 vx, vy, vz, pad;
} Vec3s;

typedef struct {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Obj8013E6F8;

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void func_8006B37C(Vec3s *v);

void func_8013E6F8(Obj8013E6F8 *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->unk24;
    sp18.vy = arg0->unk28;
    sp18.vz = arg0->unk2C;
    sp10 = sp18;
    func_8006B37C(&sp10);
}
