#include "ctx.h"

typedef struct SubA SubA;

typedef struct ObjA {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[2];
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    SubA *unk88;
} ObjA;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0;
extern u8 D_800B1CB4[];

extern void Camera_Shake_80048A20(s32);
extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Obj_PlaySE_80055424(ObjA *, s32);

void func_8013EEB8(ObjA *obj) {
    Vec3s sp18;
    s32 i;

    Camera_Shake_80048A20(0);
    sp18.x = obj->unk24;
    sp18.y = obj->unk28;
    sp18.z = obj->unk2C;
    func_800702E4(&sp18, D_800B1CB4, 1, 4, 0);
    for (i = 0x14; i >= 0; i--) {
        sp18.x = obj->unk24 + (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) + 0xFF80);
        sp18.y = obj->unk28 + ((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 10);
        sp18.z = obj->unk2C + (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) + 0xFF80);
        Effect_Spawn_80069918(0x16, &sp18);
    }
    Obj_PlaySE_80055424(obj, 0x51);
}
