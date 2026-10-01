#include "ctx.h"

typedef struct {
    char pad0[3];
    u8 unk3;
    char pad4[0x2F];
    u8 unk33;
    char pad34[0x50];
    u32 unk84;
    u16 unk88;
    u16 unk8A;
    char pad8C[4];
    u8 unk90;
    u8 unk91;
    u8 unk92;
} Struct_8004C304;

extern u8 D_800AF210_zoomBlurTimer;
extern u8 D_800AF211_scriptLookDown;

void Camera_InitScripted_8004C304(Struct_8004C304 *cam) {
    cam->unk90 = 0;
    cam->unk91 = 0;
    cam->unk92 = 0;
    cam->unk3 = 0;
    cam->unk33 = 0;
    D_800AF210_zoomBlurTimer = 0;
    cam->unk8A = 0;
    cam->unk88 = 0;
    cam->unk84 = 0;
    D_800AF211_scriptLookDown = 0;
}
