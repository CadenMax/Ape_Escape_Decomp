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

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);
extern void Effect_Break_8006AAC0(RoomObj *arg0, s16 arg1, s32 arg2);
extern void Gimmick_FallToGround_80091678(RoomObj *arg0, Arg *arg1);

s32 Breakable_Update_800914CC(Arg *arg0) {
    RoomObj *obj;
    s16 t;
    s16 v;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[arg0->unk4];
    if (arg0->unk2 != 0) {
        return 0;
    }
    t = obj->contact;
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
                obj->flags |= 0x8000;
                Pad_Vibrate_8001418C(0, 1, 3);
                if (obj->model >= 0) {
                    D_800B4E24_roomModels[obj->model].areaMask = 0;
                    if (D_800EC410_game.room == 0x1D) {
                        Effect_Break_8006AAC0(obj, obj->model, 2);
                        return 0;
                    }
                    Effect_Break_8006AAC0(obj, obj->model, 1);
                    return 0;
                }
                return 0;
            }
            if (obj->model >= 0) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], v);
            }
            arg0->unk6++;
        }
    }
    Gimmick_FallToGround_80091678(obj, arg0);
    return 0;
}
