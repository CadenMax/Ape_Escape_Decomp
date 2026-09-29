#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    char pad46[2];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7E - 0x5E];
    u8 unk7E;
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Entry *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC9 - 0xB2];
    u8 unkC9;
    char padCA[0xE0 - 0xCA];
    u32 unkE0;
} Obj;

extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);
extern s16 func_80043420(s32, s32, s32);
extern void func_8001F624(VECTOR *, s32, s32, s32);
void func_8013E340(Obj *obj) {
    VECTOR v;
    Entry *e;
    s32 a;
    s32 s;
    s32 c;
    s32 t;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x3C;
        obj->unkB0 = 0x5B;
        obj->unk44 = 100;
        obj->unk4A = -0x3EFF;
        obj->unk48 = 0;
        obj->unk28 = obj->unk9C - 0xD7;
        obj->unkE0 |= 0x200;
        obj->unk7F = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk5C = obj->unk88[0].unk0;
        if ((u8)(obj->unk7E - 0x59) < 3) {
            obj->unkE0 |= 0x80000;
            obj->unk5C = (obj->unk88[obj->unk7F].unk0 + obj->unk88[obj->unk7F].unk2) >> 1;
        } else {
            obj->unkE0 &= ~0x80000;
        }
        Obj_Countdown_800558AC(obj, 0);
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if (obj->unkC9 != 0) {
        obj->unkC9--;
    } else {
        Obj_Countdown_800558AC(obj, 0x16);
        if (Player_WithinXZ_80057114(obj->unk9A, obj->unk9E, 0x800) != 0) {
            Obj_PlaySE_80055424(obj, 0x81);
        }
    }
    if ((obj->unkE0 >> 19) & 1) {
        t = obj->unk5C - 2;
        if (t < ((u16 *)obj->unk88)[obj->unk7F * 2]) {
            s32 d = ((u16 *)obj->unk88)[obj->unk7F * 2] - t;
            s32 n = ((u16 *)obj->unk88)[obj->unk7F * 2 + 1] + 1;
            t = n - d;
        }
        obj->unk5C = t;
    }
    if (!((obj->unkE0 >> 2) & 1)) {
        a = ((obj->unk5C - ((u16 *)obj->unk88)[obj->unk7F * 2]) << 12) / (((u16 *)obj->unk88)[obj->unk7F * 2 + 1] - ((u16 *)obj->unk88)[obj->unk7F * 2] + 1);
        a = (a + 0x5FA) % 4096;
        s = (func_8002FC40(a) * 797) >> 12;
        c = (func_8002FB70(a) * 797) >> 12;
        func_80058240(obj, 0x78, obj->unk24 + s, obj->unk28, obj->unk2C + c, 1, 0x203);
        v.vx = obj->unk24 + s;
        v.vy = obj->unk28;
        v.vz = obj->unk2C + c;
        func_8001F624(&v, func_80043420(v.vx, v.vy, v.vz), 100, *(s32 *)0x1F8003FC);
    }
}
