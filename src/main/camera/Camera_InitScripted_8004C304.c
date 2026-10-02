#include "ctx.h"

typedef struct {
    char pad0[3];
    u8 motionHook;                      // CameraActor.motionHook
    char pad4[0x2F];
    u8 snap;                            // CameraActor.snap
    char pad34[0x50];
    u32 script;                         // CameraActor.script
    u16 timer;                          // CameraActor.timer
    u16 duration;                       // CameraActor.duration
    char pad8C[4];
    u8 mode;                            // CameraActor.mode
    u8 aim;                             // CameraActor.aim
    u8 unk92;
} Struct_8004C304;

extern u8 D_800AF210_zoomBlurTimer;
extern u8 D_800AF211_scriptLookDown;

void Camera_InitScripted_8004C304(Struct_8004C304 *cam) {
    cam->mode = 0;
    cam->aim = 0;
    cam->unk92 = 0;
    cam->motionHook = 0;
    cam->snap = 0;
    D_800AF210_zoomBlurTimer = 0;
    cam->duration = 0;
    cam->timer = 0;
    cam->script = 0;
    D_800AF211_scriptLookDown = 0;
}
