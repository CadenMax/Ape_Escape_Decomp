#include "ctx.h"

typedef struct Obj {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
    char pad2E[0x50 - 0x2E];
    u32 unk50;
    char pad54[0x84 - 0x54];
    u8 unk84;
    char pad85[0x8F - 0x85];
    u8 unk8F;
    char pad90[0xCA - 0x90];
    s8 unkCA;
} Obj;

typedef struct Big {
    u8 data[0xE4];
} Big;

extern s32 D_80143168;
extern s32 D_80143160;
extern Big D_800E6A20_zako[];
extern u8 D_800B1D08[];
extern u16 D_800AE9D0;

extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80051E54(Obj *);
extern void func_8013F354(Obj *, Big *);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void func_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
void func_8013F020(Obj *obj) {
    SVECTOR pos;
    SVECTOR r;
    s32 i;
    u16 t;

    if ((obj->unk50 >> 28) == 0xB && D_80143168 == 0) {
        if (obj->unk8F == 0) {
            D_80143160 |= 1;
        } else {
            D_80143160 |= 2;
        }
        obj->unk84 = 0x14;
        D_80143168 = 10;
        Obj_PlaySE_80055424(obj, 0xB7);
        func_80051E54(obj);
        func_8013F354(obj, &D_800E6A20_zako[obj->unkCA]);
        func_800A3820(&r, 0, 8);
        r.vx = obj->unk24;
        r.vy = obj->unk28 - 0x80;
        r.vz = obj->unk2C;
        pos = r;
        Effect_Spawn_80069918(0x113, &pos);
        for (i = 0; i < 3; i++) {
            t = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = t;
            r.vx = (t >> 4) & 0xFF0;
            t = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = t;
            r.vy = (t >> 4) & 0xFF0;
            t = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = t;
            r.vz = (t >> 4) & 0xFF0;
            func_800702E4(&pos, D_800B1D08, 1, i, &r);
        }
    }
}
