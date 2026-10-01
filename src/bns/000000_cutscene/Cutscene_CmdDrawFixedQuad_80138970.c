#include "ctx.h"

typedef struct {
    s16 vx, vy, vz, pad;
} Vec3s;

extern u8 D_800F5B63_cutsceneScene;

extern void *func_800A3820(void *, s32, s32);
extern void Cutscene_DrawFixedQuad_80138A00(void);

// Command 25 (D_8013C21C_cmdHandlers[25]): copies the packet's 3 halfwords into an unused SVECTOR; only when the in-game scene D_800F5B60_cutsceneReq+3 is 7 does it call Cutscene_DrawFixedQuad_80138A00.
void Cutscene_CmdDrawFixedQuad_80138970(s32 cmd, u16 *packet) {
    u8 unused[0x40];
    Vec3s vecCopy;
    Vec3s vec;

    func_800A3820(&vec, 0, 8);
    vec.vx = packet[0];
    vec.vy = packet[1];
    vec.vz = packet[2];
    vecCopy = vec;
    if (D_800F5B63_cutsceneScene == 7) {
        Cutscene_DrawFixedQuad_80138A00();
    }
}
