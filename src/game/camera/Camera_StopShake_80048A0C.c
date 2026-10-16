#include "ctx.h"

typedef struct {
    u8 pad[8];
    u8 timer;                           // frames of shake left (10 / 11 / 12 by level); offsets halve below 4
    u8 level;                           // strength of the running shake (Camera_Shake arg, 0..2)
} Struct_800E6A10;

extern Struct_800E6A10 D_800E6A10_camShake;

// Cancels any camera shake.
void Camera_StopShake_80048A0C(void) {
    D_800E6A10_camShake.timer = 0;
    D_800E6A10_camShake.level = 0;
}
