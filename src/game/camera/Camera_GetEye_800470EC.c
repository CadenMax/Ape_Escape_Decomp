#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} __attribute__((packed)) UnkStruct8;

extern struct {
    u8 pad[0x8260];
    UnkStruct8 unk8260;
} D_800EC410_game;

void Camera_GetEye_800470EC(UnkStruct8 *out) {
    *out = D_800EC410_game.unk8260;
    // empty asm label: keeps reorg from moving the last swr into the jr delay slot; needed for the byte match
    __asm__ volatile("0:" : : : "memory");
}
