#include "ctx.h"
#include "game.h"
#include "camera.h"

typedef struct Vec3sA {
    s16 x;
    s16 y;
    s16 z;
} Vec3sA;

extern void Effect_Spawn_80069918(s32 arg0, Vec3sA *arg1);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern s32 Camera_StartScript_8004BB88(s32, s32, s32);

extern Game D_800EC410_game;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800AF211_scriptLookDown;
extern Vec3sA D_800B4E48_playerBodyPoint;

void CameraScript_Event_8004BA2C(s32 event) {
    switch (event) {
    case 1:
        break;
    case 2:
        Game_Transition_8005D130(0x13, D_800EC410_game.room, D_800EC410_game.entrance);
        Camera_StartScript_8004BB88(1, 0, 0);
        D_800E6990_cameraCtl.forced = 1;
        D_800E6990_cameraCtl.blend = 0;
        break;
    case 3:
        Effect_Spawn_80069918(0x119, &D_800B4E48_playerBodyPoint);
        Pad_Vibrate_8001418C(1, 0xB4, 9);
        break;
    case 4:
        D_800AF211_scriptLookDown = 1;
        break;
    case 5:
        D_800AF211_scriptLookDown = 0;
        break;
    }
}