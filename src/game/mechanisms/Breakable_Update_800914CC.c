#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 1 = broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 meshSlot;                       // index of the next unk8[] slot holding the mesh to bind (starts at 3); >= 8 or a negative mesh breaks it
    s16 unk8[8];
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);
extern void Effect_Break_8006AAC0(RoomObj *arg0, s16 arg1, s32 arg2);
extern void Mechanism_FallToGround_80091678(RoomObj *arg0, Arg *arg1);

s32 Breakable_Update_800914CC(Arg *e) {
    RoomObj *obj;
    s16 hit;
    s16 v;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state != 0) {
        return 0;
    }

    hit = obj->contact;
    if (hit >= 0) {
        // unk8[0] = 1: only contact codes with (& 0xFF00) == 0x800 count. Attack words 0x8xx in C include the
        // Magic Punch's 0x836 (MagicPunch_Update_8007A574, also PlayerShot_Spawn_80085324 case 5) and the zako crash sphere
        // 0x800 (Zako_AddHitSphereAttack800_8005838C). Room 0x5F's help text reads "Walls that look strange may be breakable
        // with the Magic Punch" (PAL .bin 0x2B1B23), and its three Breakables all have unk8[0] = 1 (seen in PCSX-Redux, in-game tests round 14).
        if (e->unk8[0] == 1 && (hit & 0xFF00) != 0x800) {
            return 0;
        }

        // unk8[1] counts hits, unk8[2] is the hits per mesh step, unk8[3..7] the meshes in order
        Camera_Shake_80048A20(0);
        e->unk8[1]++;
        if (e->unk8[1] >= e->unk8[2]) {
            e->unk8[1] = 0;
            idx = (u8) e->meshSlot;
            if (idx >= 8 || (v = e->unk8[idx]) < 0) {
                e->state = 1;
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

            e->meshSlot++;
        }
    }

    Mechanism_FallToGround_80091678(obj, e);
    return 0;
}
