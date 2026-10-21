#include "ctx.h"
#include "pad.h"


typedef struct {
    s32 stick;                          // stick sample word written to Pad.samples[head]
    u32 buttons;                        // raw active-low button bytes; 0 ends the demo
} Rec;

extern Pad D_800E53E0_pad;
extern PadRecv D_800E5390_padBufs[2];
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
    PadRecv *pad;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = &D_800E53E0_pad.samples[idx].w;
    n = D_800A8B34_demoInputIdx;
    pad = &D_800E5390_padBufs[0];
    if (pad->status != 0xFF && (~((pad->btn[0] << 8) | pad->btn[1]) & 0x9F0)) {
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x22;
    }

    if (D_800A8B30_demoInput[n].buttons == 0) {
end:
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x20;
    }

    *p = D_800A8B30_demoInput[n].stick;
    *(u16 *)&pad->btn[0] = D_800A8B30_demoInput[n].buttons;
    b = D_800A8B30_demoInput[n].buttons;
    nb = ~(((b & 0xFF) << 8) | (b >> 8));
    D_800E53E0_pad.changed = D_800E53E0_pad.held ^ nb;
    D_800E53E0_pad.held = nb;
    D_800E53E0_pad.rightGesture[idx] = 0;
    D_800E53E0_pad.head = idx;

    if (n >= 0xE0F) {
        // shares the end-of-demo block above; a copy here does not merge. Needed for the byte match
        goto end;
    }

    D_800A8B34_demoInputIdx = n + 1;
    return 0;
}
