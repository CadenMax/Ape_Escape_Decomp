#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

typedef struct Entity801404FC {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x7C - 0x2E];
    s8 unk7C;
} Entity801404FC;

extern u8 D_80142A64[];

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void func_80070310(Vec3s *v, u8 *arg1);
extern void func_800881F8(s32 arg0);
extern void Obj_PlaySE_80055424(Entity801404FC *arg0, s32 arg1);

void func_801404FC(Entity801404FC *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    sp10 = sp18;
    func_80070310(&sp10, D_80142A64);
    func_800881F8(arg0->unk7C);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
