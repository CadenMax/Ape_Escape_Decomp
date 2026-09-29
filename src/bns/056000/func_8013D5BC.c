#include "ctx.h"

typedef struct Thing {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x44 - 0x2E];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x60 - 0x5E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA8 - 0x9A];
    s16 unkA8;
    char padAA[0xE0 - 0xAA];
    u32 unkE0;
} Thing;

extern u16 D_800AE9D0;
extern u8 D_80141164[];
extern u8 D_800B1DB0[];
extern s32 func_8013D3B4(Thing *);
extern void func_8005838C(Thing *, SVECTOR *, s32, s32);
extern void func_800553EC(Thing *, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80070310(SVECTOR *, u8 *);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void func_800702E4(SVECTOR *, u8 *, int, int, s16 *);

void func_8013D5BC(Thing *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    if (func_8013D3B4(e) == 0) {
        return;
    }
    e->unk44 = 1;
    pos.vx = e->unk24;
    pos.vy = e->unk28 - e->unk46 / 2;
    pos.vz = e->unk2C;
    func_8005838C(e, &pos, 0x12C, 0x204);
    func_800553EC(e, 2);
    Pad_Vibrate_8001418C(1, 0xF0, 5);
    Sound_PlaySE_800878D0(0x80);
    Sound_PlaySE_800878D0(0x79);
    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80) * 2;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80);
        p2.vz = pos.vz + ((((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1)) >> 8) - 0x80) * 2;
        Effect_Spawn_80069918(6, &p2);
    }
    func_800702E4(&pos, D_800B1DB0, 1, 0, &e->unk60);
    func_80070310(&pos, D_80141164);
    func_80070310(&pos, D_80141164 + 0xC);
    e->unk80 = 8;
    e->unk7F = 8;
    e->unk5C = e->unk88[0x10];
    e->unkA8 = 0x118;
    e->unkE0 &= ~0x10000;
    e->unk98 = 0;
    e->unk96 = 0;
    e->unk94 = 0;
}
