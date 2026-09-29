#include "ctx.h"

typedef struct {
    s16 x, y, z;
} Vec3s16;

typedef struct {
    u16 x;
    s16 y;
    s32 a;
    s32 b;
} Out;

typedef struct {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x4C];
    u8 unk7A;
    u8 unk7B[5];
    u16 unk80;
    s16 unk82;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern u8 D_800F4670_cameraEye[];
extern u8 D_800E7980_viewMatrix[];
extern s32 Vec_DistanceXZ_800345F4(void *, void *);
extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern s32 func_80031350(Vec3s16 *, Out *, s32 *, s32 *);

s32 func_80039404(void) {
    Vec3s16 sp10;
    Out sp18;
    s32 temp;
    u16 x;
    s32 y;
    s32 y2;
    u8 t;

    t = D_800B4DC8_curMonkey->unk7A;
    if (t == 0 || t == 2) {
        return 1;
    }
    if (Vec_DistanceXZ_800345F4(&D_800B4DC8_curMonkey->unk24, D_800F4670_cameraEye) >= 0x1771) {
        return 1;
    }
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    sp10.x = D_800B4DC8_curMonkey->unk24;
    sp10.y = D_800B4DC8_curMonkey->unk28;
    sp10.z = D_800B4DC8_curMonkey->unk2C;
    temp = func_80031350(&sp10, &sp18, &sp18.a, &sp18.b);
    x = sp18.x;
    D_800B4DC8_curMonkey->unk80 = x;
    y = sp18.y;
    sp10.x = D_800B4DC8_curMonkey->unk24;
    sp10.y = D_800B4DC8_curMonkey->unk28 - 0x190;
    sp10.z = D_800B4DC8_curMonkey->unk2C;
    func_80031350(&sp10, &sp18, &sp18.a, &sp18.b);
    D_800B4DC8_curMonkey->unk82 = y2 = sp18.y;
    if ((u16)(x + 0x32) < 0x1E5 && (s16)y >= -0x19 && (s16)y < 0x11A && temp > 0) {
        return 0;
    }
    return 1;
}
