#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4s;

typedef struct {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Obj8013ECE4;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void func_8006B37C(Vec4s *v);

void func_8013ECE4(Obj8013ECE4 *arg0) {
    Vec4s sp10;
    Vec4s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = arg0->unk24;
    sp18.unk2 = arg0->unk28;
    sp18.unk4 = arg0->unk2C;
    sp10 = sp18;
    func_8006B37C(&sp10);
}
