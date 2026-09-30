#include "ctx.h"
#include "pad.h"


typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk800E5390;

typedef struct {
    s32 unk0;
    u32 unk4;
} Rec;

extern Pad D_800E53E0_pad;
extern Unk800E5390 D_800E5390_padBufs;
extern Rec *D_800A8B30_demoInput;
extern s32 D_800A8B34_demoInputIdx;
extern s32 D_800A8B38_demoPlaying;

// Attract-demo playback, called each frame by Pad_Update_80013254 while
// D_800A8B38_demoPlaying is set (the title's idle timeout starts a demo, mode
// 0x24). Feeds the next recorded pad word from D_800A8B30_demoInput (at most 0xE0F
// frames) into the controller buffer D_800E53E0_pad. Returns an exit reason for
// Game_Transition_8005D130: 0x22 when a real button is pressed, 0x20 when the recording
// ends, else 0.
s32 Demo_NextInput_80013120(void) {
    u32 idx;
    s32 *p;
    u32 b;
    s32 nb;
    s32 n;
    Unk800E5390 *pad;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = &D_800E53E0_pad.samples[idx].w;
    n = D_800A8B34_demoInputIdx;
    pad = &D_800E5390_padBufs;
    if (pad->unk0 != 0xFF && (~((pad->unk2 << 8) | pad->unk3) & 0x9F0)) {
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x22;
    }
    if (D_800A8B30_demoInput[n].unk4 == 0) {
end:
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x20;
    }
    *p = D_800A8B30_demoInput[n].unk0;
    *(u16 *)&pad->unk2 = D_800A8B30_demoInput[n].unk4;
    b = D_800A8B30_demoInput[n].unk4;
    nb = ~(((b & 0xFF) << 8) | (b >> 8));
    D_800E53E0_pad.changed = D_800E53E0_pad.held ^ nb;
    D_800E53E0_pad.held = nb;
    D_800E53E0_pad.rightGesture[idx] = 0;
    D_800E53E0_pad.head = idx;
    if (n >= 0xE0F) {
        goto end;
    }
    D_800A8B34_demoInputIdx = n + 1;
    return 0;
}
