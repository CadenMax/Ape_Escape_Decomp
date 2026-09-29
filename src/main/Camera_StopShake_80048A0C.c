#include "ctx.h"

typedef struct {
    u8 pad[8];
    u8 unk8;
    u8 unk9;
} Struct_800E6A10;

extern Struct_800E6A10 D_800E6A10_camShake;

// Cancels any camera shake.
void Camera_StopShake_80048A0C(void) {
    D_800E6A10_camShake.unk8 = 0;
    D_800E6A10_camShake.unk9 = 0;
}
