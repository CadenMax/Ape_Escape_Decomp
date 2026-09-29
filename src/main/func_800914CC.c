#include "ctx.h"

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[4];
    s16 unk1E;
    u8 pad20[0x18];
} Obj;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[8];
} Arg;

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[8];
} Elem;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad130[0x8214 - 0x8130];
    Obj *unk8214;
} StructEC410;

extern StructEC410 D_800EC410;
extern Elem *D_800B4E24;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void func_80015CE8(void *arg0, s32 arg1);
extern void func_8006AAC0(Obj *arg0, s16 arg1, s32 arg2);
extern void func_80091678(Obj *arg0, Arg *arg1);

s32 func_800914CC(Arg *arg0) {
    Obj *obj;
    s16 t;
    s16 v;
    s32 idx;

    obj = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk2 != 0) {
        return 0;
    }
    t = obj->unk1E;
    if (t >= 0) {
        if (arg0->unk8[0] == 1 && (t & 0xFF00) != 0x800) {
            return 0;
        }
        Camera_Shake_80048A20(0);
        arg0->unk8[1]++;
        if (arg0->unk8[1] >= arg0->unk8[2]) {
            arg0->unk8[1] = 0;
            idx = (u8) arg0->unk6;
            if (idx >= 8 || (v = arg0->unk8[idx]) < 0) {
                arg0->unk2 = 1;
                obj->unk18 |= 0x8000;
                Pad_Vibrate_8001418C(0, 1, 3);
                if (obj->unkE >= 0) {
                    D_800B4E24[obj->unkE].unk16 = 0;
                    if (D_800EC410.unk812E == 0x1D) {
                        func_8006AAC0(obj, obj->unkE, 2);
                        return 0;
                    }
                    func_8006AAC0(obj, obj->unkE, 1);
                    return 0;
                }
                return 0;
            }
            if (obj->unkE >= 0) {
                func_80015CE8(&D_800B4E24[obj->unkE], v);
            }
            arg0->unk6++;
        }
    }
    func_80091678(obj, arg0);
    return 0;
}
