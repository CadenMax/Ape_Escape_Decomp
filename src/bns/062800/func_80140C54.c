#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0xC2 - 0x30];
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    u8 unkC8;
    u8 unkC9;
} Actor;

extern u8 D_80144AEC[];
extern u16 D_800AE9D0;

extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);

void func_80140C54(Actor *arg0) {
    Vec3s sp18;
    s32 t;
    s32 n;
    s32 base;
    s16 v;

    t = arg0->unkC9;
    n = 30 - t;
    base = 0x1800;
    v = ((n * base) / 30) * n / 30;
    arg0->unkC4 = (((t * 0x5000) / 30) + base) * n / 30;
    arg0->unkC6 = v;
    arg0->unkC2 = v;
    if (arg0->unkC9 % 3) {
        return;
    }
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    func_800702E4(&sp18, &D_80144AEC[0], 1, 0, 0);
    func_800702E4(&sp18, &D_80144AEC[0x54], 1, 0, 0);
    if (arg0->unkC9 % 18 == 0) {
        sp18.y -= 0x20;
        func_800702E4(&sp18, &D_80144AEC[0xA8], 1, 0, 0);
        Sound_PlaySE_800878D0(9);
    }
    if (arg0->unkC9 < 8U) {
        func_800702E4(&sp18, &D_80144AEC[0xFC], 1, 0, 0);
    }
    if (arg0->unkC9 < 30U) {
        sp18.y -= ((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * 4;
        sp18.x += (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) - 0x80) * 4;
        sp18.z += (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) - 0x80) * 4;
        Effect_Spawn_80069918(0x112, &sp18);
    }
}
