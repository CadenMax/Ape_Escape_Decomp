#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} __attribute__((packed)) UnkStruct8;

extern struct {
    u8 pad[0x8260];
    UnkStruct8 unk8260;
} D_800EC410;

void Camera_GetEye_800470EC(UnkStruct8 *arg0) {
    *arg0 = D_800EC410.unk8260;
    __asm__ volatile("0:" : : : "memory");
}
