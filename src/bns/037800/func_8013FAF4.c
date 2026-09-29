#include "ctx.h"

typedef struct Obj {
    char pad0[0xB4];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    u32 unkE0;
} Obj;

typedef struct Cam {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
} Cam;

extern u32 D_800EC410;
extern Cam D_800EC2A0_player;
extern u16 D_800AE9D0;

extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_8013F984(SVECTOR *, SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005830C(Obj *, s32);
extern void Obj_Countdown_800558AC(Obj *, s32);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);

void func_8013FAF4(Obj *obj, SVECTOR *pos) {
    SVECTOR v;
    s32 i;
    s32 scale;
    u16 t;

    if (D_800EC410 % 5 == 0 || (t = D_800AE9D0 * 5 + 1, D_800AE9D0 = t, ((t >> 8) & 3) == 0)) {
        Obj_PlaySE_80055424(obj, 0x5B);
    }
    if (!(obj->unkE0 & 1) && D_800EC410 % 3 == 0) {
        v.vx = D_800EC2A0_player.unk24;
        v.vy = D_800EC2A0_player.unk28;
        v.vz = D_800EC2A0_player.unk2C;
        func_8013F984(pos, &v);
    }
    for (i = 8; i > 0; i--) {
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        v.vx = (t >> 8) - 0x80;
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        v.vy = (t >> 8) - 0x80;
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        v.vz = (t >> 8) - 0x80;
        func_80030200(&v, &v);
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        scale = ((t >> 8) << 10) / 255;
        v.vx = pos->vx + ((v.vx * scale) >> 12);
        v.vy = pos->vy + ((v.vy * scale) >> 12);
        v.vz = pos->vz + ((v.vz * scale) >> 12);
        func_8013F984(pos, &v);
    }
    if (!(obj->unkE0 & 1)) {
        if (func_8005830C(obj, 0) == 6) {
            obj->unkE0 |= 1;
            Obj_Countdown_800558AC(obj, 0x1E);
        } else {
            obj->unkB4 = func_80058240(obj, 0x400, pos->vx, pos->vy, pos->vz, 0x401, 0x103);
        }
    }
}
