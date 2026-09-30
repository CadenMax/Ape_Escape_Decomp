#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);

s32 Gimmick_BreakOnTriggerUpdate_801412C4(Arg0 *arg0) {
    RoomObj *temp_s0;
    SpawnEntry *temp_v1;
    s32 temp_s1;

    temp_s0 = &D_800EC410_game.roomObjs[arg0->unk4];
    if (arg0->unk2 == 0) {
        temp_v1 = &D_800EC410_game.spawnEntries[arg0->unk8];
        temp_s1 = temp_v1->state;
        if (temp_s1 == 1) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = temp_s1;
            temp_s0->flags |= 0x8000;
            if (temp_s0->model >= 0) {
                D_800B4E24_roomModels[temp_s0->model].areaMask = 0;
                Effect_Break_8006AAC0(temp_s0, temp_s0->model, 1);
            }
        }
    }
    return 0;
}
