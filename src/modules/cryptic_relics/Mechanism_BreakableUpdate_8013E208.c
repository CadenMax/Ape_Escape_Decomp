#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);
extern void Effect_Break_8006AAC0(RoomObj *arg0, s16 arg1, s32 arg2);
extern void Effect_SpawnAtPlayer_8006AB70(void);
extern void Effect_SpawnChunks_80070310(RoomObj *, void *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern u8 D_8013E980_breakableChunks[];
extern void Mechanism_FallToGround_80091678(RoomObj *arg0, Mechanism *arg1);

s32 Mechanism_BreakableUpdate_8013E208(Mechanism *e) {
    RoomObj *obj;
    s16 contact;
    s16 v;
    s32 stage;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == 0) {
        contact = obj->contact;
        if (contact >= 0) {
            Effect_SpawnAtPlayer_8006AB70();
            e->unkA++;
            if (e->unkA >= e->unkC) {
                e->unkA = 0;
                stage = (u8) e->unk6;
                // unk8..count read as an s16[8] list; the array view is what matches (plain pointer indexing swaps an addu)
                if (stage >= 8 || (v = ((struct { s16 a[8]; } *)&e->unk8)->a[stage]) < 0) {
                    e->state = 2;
                    obj->flags |= 0x8000;

                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0;
                        Camera_Shake_80048A20(2);
                        Effect_SpawnChunks_80070310(obj, D_8013E980_breakableChunks);
                        Effect_Explosion_8006B450(obj->x, obj->y, obj->z);
                        Sound_PlaySEAt_80087AF8(0x6C, obj);
                        Pad_Vibrate_8001418C(1, 0xA0, 7);
                    } else {
                        Pad_Vibrate_8001418C(0, 1, 3);
                    }

                    goto end;
                }

                if (obj->model >= 0) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], v);
                }

                e->unk6++;
            }
        }

        Mechanism_FallToGround_80091678(obj, e);
    }
end:
    return 0;
}
