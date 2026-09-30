#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    u16 unk4;
} Struct800BAE44;

extern Struct800BAE44 D_800BAE44_captureFxPos;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Struct8006C704Arg;

// // Arms the 0x1E-frame capture effect D_800BAE40_captureFx at a point 0x40 above arg. Called by Capture_Update_8007C300 as a capture starts (D_800F5234_captureTimer == 0x26) and bns FinalGet_CaptureSequence.
void Capture_StartEffects_8006C704(Struct8006C704Arg *pos) {
    D_800BAE44_captureFxPos.unk0 = pos->unk0;
    D_800BAE44_captureFxPos.unk2 = pos->unk4 - 0x40;
    *((u8 *)&D_800BAE44_captureFxPos - 4) = 0x1E;
    D_800BAE44_captureFxPos.unk4 = pos->unk8;
}
