#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800E69C8_camRadarView;

extern void Camera_FollowBoat_8004B61C(void);
extern void Camera_CallStageObjHook_8004B5B0(s32, s32);
extern s32 RCCar_CameraFollows_8004A998(void);
extern void Camera_FollowRCCar_8004AA78(s32);
extern s32 Camera_IsSpecterLandRide_8004A960(void);
extern void func_8013D000(s32);
extern s32 StageActor_CameraFollow_8005AC48(s32);
extern void Camera_FollowStep_80049614(s32, s32);

void Camera_UpdateFollow_800482E0(s32 arg0) {
    if (D_800EC410_game.playerMode == 3) {
        Camera_FollowBoat_8004B61C();
        return;
    }
    if (D_800EC410_game.playerMode == 1) {
        Camera_CallStageObjHook_8004B5B0(1, arg0);
        return;
    }
    if (RCCar_CameraFollows_8004A998() != 0) {
        Camera_FollowRCCar_8004AA78(arg0);
        return;
    }
    if (Camera_IsSpecterLandRide_8004A960() != 0) {
        func_8013D000(arg0);
        return;
    }
    if ((StageActor_CameraFollow_8005AC48(arg0) == 0) && (D_800E69C8_camRadarView != 1)) {
        Camera_FollowStep_80049614(arg0, 0);
    }
}
