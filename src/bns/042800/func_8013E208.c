#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[8];
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void func_80015CE8(void *arg0, s32 arg1);
extern void func_8006AAC0(RoomObj *arg0, s16 arg1, s32 arg2);
extern void func_8006AB70(void);
extern void func_80070310(RoomObj *, void *);
extern void func_8006B450(s32, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern u8 D_8013E980[];
extern void func_80091678(RoomObj *arg0, Arg *arg1);

s32 func_8013E208(Arg *arg0) {
    RoomObj *obj;
    s16 t;
    s16 v;
    s32 idx;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    if (arg0->unk2 != 0) {
        goto end;
    }
    t = obj->contact;
    if (t >= 0) {
        func_8006AB70();
        arg0->unk8[1]++;
        if (arg0->unk8[1] >= arg0->unk8[2]) {
            arg0->unk8[1] = 0;
            idx = (u8) arg0->unk6;
            if (idx >= 8 || (v = arg0->unk8[idx]) < 0) {
                arg0->unk2 = 2;
                obj->flags |= 0x8000;
                if (obj->model >= 0) {
                    D_800B4E24[obj->model].areaMask = 0;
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

            if (obj->model >= 0) {
                func_80015CE8(&D_800B4E24[obj->model], v);
            }
            arg0->unk6++;
        }
    }
    func_80091678(obj, arg0);
end:
    return 0;
}
