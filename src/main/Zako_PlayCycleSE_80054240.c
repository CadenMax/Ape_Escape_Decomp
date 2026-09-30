#include "ctx.h"
#include "zako.h"

typedef struct Struct80054240Entry {
    u16 unk0;
    u16 unk2;
} Struct80054240Entry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);
extern u16 D_800AE9D0_rand1;

// plays a random SE 0x70/0x71 at frame start+8 of anim 0 while Spike is within the 0x600 box; func_800542E0 + 11 BNS handlers
void Zako_PlayCycleSE_80054240(Zako *arg0) {
    u16 temp_v0;

    if (arg0->anim == 0) {
        if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x600) != 0) {
            if (arg0->animFrame == ((Struct80054240Entry *)arg0->animTable)[arg0->anim].unk0 + 8) {
                temp_v0 = (D_800AE9D0_rand1 * 5) + 1;
                D_800AE9D0_rand1 = temp_v0;
                if ((temp_v0 >> 8) & 1) {
                    Obj_PlaySE_80055424(arg0, 0x70);
                } else {
                    Obj_PlaySE_80055424(arg0, 0x71);
                }
            }
        }
    }
}
