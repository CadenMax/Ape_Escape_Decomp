#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3h;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x8C - 0x2E];
    u8 unk8C;
    u8 unk8D;
} StructB4E84;

typedef struct {
    s32 unk0;
} StructEC410;

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} StructEC2A0;

typedef struct {
    u8 pad0[0x180];
    u16 unk180;
    u16 unk182;
} StructE53E0;

extern StructB4E84 *D_800B4E84;
extern StructEC410 D_800EC410;
extern StructEC2A0 D_800EC2A0_player;
extern StructE53E0 D_800E53E0;
extern u8 D_800B1E04[];

extern void func_8006EF68(Vec3h *arg0);
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006C018(void) {
    Vec3h sp18;
    StructB4E84 *p;
    s32 mask;

    p = D_800B4E84;
    sp18.y = p->unk28 + 0x20;
    if (!(D_800EC410.unk0 & 1)) {
        mask = ((D_800E53E0.unk180 | D_800E53E0.unk182) != 0) * 8;
        sp18.x = p->unk24 - (D_800EC2A0_player.unk60 / 64);
        sp18.z = p->unk2C - (D_800EC2A0_player.unk64 / 64);
        func_8006EF68(&sp18);
        if (!(D_800EC410.unk0 & (mask + 7))) {
            sp18.x = p->unk24;
            sp18.z = p->unk2C;
            func_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        }
    }
    sp18.y = p->unk28;
    if (D_800B4E84->unk8D & 0x10) {
        sp18.x = p->unk24 - (D_800EC2A0_player.unk64 / 20);
        sp18.z = p->unk2C + (D_800EC2A0_player.unk60 / 20);
        func_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &sp18);
    }
    if (D_800B4E84->unk8C & 0x10) {
        sp18.x = p->unk24 + (D_800EC2A0_player.unk64 / 20);
        sp18.z = p->unk2C - (D_800EC2A0_player.unk60 / 20);
        func_800702E4(&sp18, D_800B1E04, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &sp18);
    }
}
