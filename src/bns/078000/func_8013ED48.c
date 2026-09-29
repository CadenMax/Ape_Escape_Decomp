#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
} Entity;

extern u32 D_800EC410;
extern u16 D_800AE9D0;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013ED48(Entity *arg0) {
    Vec3s sp10;
    s32 t;
    s32 ang;

    if ((D_800EC410 % 5 == 0) || (D_800EC410 % 17 == 0)) {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        t = arg0->unkAC + ((s32) ((D_800AE9D0 >> 8) << 12) / 510);
        ang = (t + 0xC00) % 0x1000;
        sp10.x = arg0->unk24 + ((func_8002FC40(ang) << 8) >> 12);
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp10.y = arg0->unk28 - ((D_800AE9D0 >> 9) + 0xFA);
        sp10.z = arg0->unk2C + ((func_8002FB70(ang) << 8) >> 12);
        Effect_Spawn_80069918(0x102, &sp10);
        Obj_PlaySE_80055424(arg0, 0x4D);
        Obj_PlaySE_80055424(arg0, 0x6C);
    }
}
