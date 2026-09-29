#include "ctx.h"

typedef struct Thing {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Thing;

extern u16 D_800AE9D0;
extern u8 D_80141064[];
extern u8 D_800B1DB0[];
extern void Obj_PlaySE_80055424(Thing *, int);
extern void func_80070310(SVECTOR *, u8 *);
extern void Camera_Shake_80048A20(int);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void func_800702E4(SVECTOR *, u8 *, int, int, s16 *);

void func_8013D040(Thing *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    pos.vx = e->unk24 + (e->unk60 * 5 >> 5);
    pos.vy = e->unk28;
    pos.vz = e->unk2C + (e->unk64 * 5 >> 5);
    Obj_PlaySE_80055424(e, 0x4D);
    func_80070310(&pos, D_80141064);
    Camera_Shake_80048A20(2);
    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vz = pos.vz + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80) * 4;
        Effect_Spawn_80069918(6, &p2);
    }
    Effect_Spawn_80069918(0x113, &pos);
    func_800702E4(&pos, D_800B1DB0, 2, 0, &e->unk60);
}
