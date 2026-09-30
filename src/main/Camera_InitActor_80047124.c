#include "ctx.h"
#include "game.h"
#include "camera.h"

extern Game D_800EC410_game;
extern void Camera_InitFollow_800493F4(void);
extern void Camera_InitScripted_8004C304(void);

void Camera_InitActor_80047124(CameraActor *arg0, s32 arg1) {
    arg0->eyeOfsY = -0x172;
    arg0->atOfsY = -0x6E;
    arg0->baseDist = 0x460;
    arg0->eye = D_800EC410_game.cameraEye;
    arg0->at = D_800EC410_game.cameraAt;
    arg0->dist = 0x460;
    arg0->unk2C = 0;
    arg0->padEyeY = 0;
    switch (arg1) {
    case 1:
    case 3:
        Camera_InitFollow_800493F4();
        break;
    case 4:
    case 5:
        Camera_InitScripted_8004C304();
        break;
    }
}
