#include "ctx.h"
#include "game.h"
#include "camera.h"

extern Game D_800EC410_game;
extern void Camera_InitFollow_800493F4(void);
extern void Camera_InitScripted_8004C304(void);

void Camera_InitActor_80047124(CameraActor *cam, s32 kind) {
    cam->eyeOfsY = -0x172;
    cam->atOfsY = -0x6E;
    cam->baseDist = 0x460;
    cam->eye = D_800EC410_game.cameraEye;
    cam->at = D_800EC410_game.cameraAt;
    cam->dist = 0x460;
    cam->roll = 0;
    cam->inputEyeY = 0;

    switch (kind) {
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
