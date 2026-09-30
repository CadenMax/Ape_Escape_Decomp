#include "ctx.h"
#include "player.h"

typedef union {
    s32 l;
    u16 h[2];
} Val32;

typedef struct Obj {
    u8 pad0[0x24];
    Val32 x;
    s32 y;
    Val32 z;
    u8 pad30[0x96 - 0x30];
    s16 unk96;
    u8 pad98[0xA8 - 0x98];
    u16 unkA8;
    s16 unkAA;
    u8 padAC[0xE2 - 0xAC];
    u16 unkE2;
} Obj;

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_80056DE4(Obj *, s32, s32, s32);
extern void func_80055AC0(Obj *, s16, s16, s16);
extern void func_80055A08(Obj *, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);

void func_8013E05C(Obj *arg0) {
    s32 dist;
    s32 ang;
    s32 rad;
    s32 scale;
    s32 base;

    dist = Math_AngleXZ_80046360(arg0->x.l - D_800EC2A0_player.posX, arg0->z.l - D_800EC2A0_player.posZ);
    ang = func_8002FB70(arg0->unkAA) / 32;
    if (arg0->unkE2 & 1) {
        func_80056DE4(arg0, 0x28, 0x14, 0);
    }
    rad = (dist + 0x200) % 4096;
    scale = ang + 0x12C;
    func_80055AC0(arg0,
                  (u16)D_800EC2A0_player.posX + ((func_8002FC40(rad) * scale) >> 12),
                  (u16)D_800EC2A0_player.posZ + ((func_8002FB70(rad) * scale) >> 12),
                  (s16) arg0->unkA8 >> 3);
    func_80055A08(arg0, 0x10);
    base = arg0->y + 0xB4;
    arg0->unk96 = (D_800EC2A0_player.posY - base - ang) >> 3;
    Obj_ApplyVelocity_80055510(arg0);
}
