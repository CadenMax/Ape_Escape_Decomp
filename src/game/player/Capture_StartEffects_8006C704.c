#include "ctx.h"

typedef struct {
    u16 vx;                             // 0x00 effect position x
    s16 vy;                             // 0x02 effect position y
    u16 vz;                             // 0x04 effect position z
} Struct800BAE44;

extern Struct800BAE44 D_800BAE44_captureEffectPos;

typedef struct {
    s16 x;                              // 0x00 position x (low half of an s32)
    s16 unk2;
    s16 y;                              // 0x04 position y (low half of an s32)
    s16 unk6;
    s16 z;                              // 0x08 position z (low half of an s32)
} Struct8006C704Arg;

// Arms the 0x1E-frame capture effect D_800BAE40_captureEffect at a point 0x40 above arg. Called by Capture_Update_8007C300 as a capture starts (D_800F5234_captureTimer == 0x26) and bns FinalGet_CaptureSequence.
void Capture_StartEffects_8006C704(Struct8006C704Arg *pos) {
    D_800BAE44_captureEffectPos.vx = pos->x;
    D_800BAE44_captureEffectPos.vy = pos->y - 0x40;
    *((u8 *)&D_800BAE44_captureEffectPos - 4) = 0x1E;
    D_800BAE44_captureEffectPos.vz = pos->z;
}
