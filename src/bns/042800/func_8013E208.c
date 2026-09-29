#include "ctx.h"

typedef struct {
    s16 x, y, z;
    u8 pad6[8];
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
extern void func_8006AB70(void);
extern void func_80070310(Obj *, void *);
extern void func_8006B450(s32, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);
extern u8 D_8013E980[];
extern void func_80091678(Obj *arg0, Arg *arg1);

s32 func_8013E208(Arg *arg0) {
    Obj *obj;
    s16 t;
    s16 v;
    s32 idx;

    obj = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk2 != 0) {
        goto end;
    }
    t = obj->unk1E;
    if (t >= 0) {
        func_8006AB70();
        arg0->unk8[1]++;
        if (arg0->unk8[1] >= arg0->unk8[2]) {
            arg0->unk8[1] = 0;
            idx = (u8) arg0->unk6;
            if (idx >= 8 || (v = arg0->unk8[idx]) < 0) {
                arg0->unk2 = 2;
                obj->unk18 |= 0x8000;
                if (obj->unkE >= 0) {
                    D_800B4E24[obj->unkE].unk16 = 0;
                    Camera_Shake_80048A20(2);
                    func_80070310(obj, D_8013E980);
                    func_8006B450(obj->x, obj->y, obj->z);
                    Sound_PlaySEAt_80087AF8(0x6C, obj);
                    Pad_Vibrate_8001418C(1, 0xA0, 7);
                } else {
                    Pad_Vibrate_8001418C(0, 1, 3);
                }
                goto end;
            }

            if (obj->unkE >= 0) {
                func_80015CE8(&D_800B4E24[obj->unkE], v);
            }
            arg0->unk6++;
        }
    }
    func_80091678(obj, arg0);
end:
    return 0;
}
