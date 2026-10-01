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

s32 Breakable_Update_800914CC(Arg *e) {
    RoomObj *obj;
    s16 hit;
    s16 v;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[e->unk4];
    if (e->unk2 != 0) {
        return 0;
    }
    hit = obj->contact;
    if (hit >= 0) {
        // unk8[0] = 1: only contact codes with (& 0xFF00) == 0x800 count. The attack words 0x8xx in C are the
        // Magic Punch's 0x836 (MagicPunch_Update_8007A574) and the zako crash sphere 0x800 (Zako_AddHitSphereAttack800_8005838C).
        // Room 0x5F, the Magic Punch training room ("Walls that look strange may be breakable with the Magic
        // Punch", PAL .bin 0x2B1B23), has three Breakables, all with unk8[0] = 1.
        if (e->unk8[0] == 1 && (hit & 0xFF00) != 0x800) {
            return 0;
        }
        Camera_Shake_80048A20(0);
        e->unk8[1]++;
        if (e->unk8[1] >= e->unk8[2]) {
            e->unk8[1] = 0;
            idx = (u8) e->unk6;
            if (idx >= 8 || (v = e->unk8[idx]) < 0) {
                e->unk2 = 1;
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
            e->unk6++;
        }
    }
    Gimmick_FallToGround_80091678(obj, e);
    return 0;
}
