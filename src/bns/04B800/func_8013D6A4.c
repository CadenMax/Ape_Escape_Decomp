#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    char pad2A[0x2C - 0x2A];
    u16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    char pad62[2];
    s16 unk64;
} Entity;

extern u8 D_801409C0[];
extern u8 D_80140A68[];

extern void func_800702E4(s16 *pos, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_80070310(s16 *pos, void *arg1);
extern void func_800553EC(Entity *e, s32 arg1);
extern void Obj_PlaySE_80055424(Entity *e, s32 arg1);

void func_8013D6A4(Entity *e) {
    s16 sp[3];

    sp[0] = e->unk24 + ((e->unk60 * 0x19) >> 8);
    sp[1] = e->unk28 - 0x40;
    sp[2] = e->unk2C + ((e->unk64 * 0x19) >> 8);
    func_800702E4(sp, D_801409C0, 1, 0, 0);
    func_800702E4(sp, D_801409C0 + 0x54, 1, 0, 0);
    func_80070310(sp, D_80140A68);
    func_800553EC(e, 2);
    Obj_PlaySE_80055424(e, 0x79);
}
