#include "ctx.h"
#include "zako.h"

typedef struct Struct80054240Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Struct80054240Entry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Player_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);
extern u16 D_800AE9D0_rand1;

// plays a random SE 0x70/0x71 at frame start+8 of anim 0 while Spike is within the 0x600 box; ZakoAI_Type4D_800542E0 + 10 BNS handlers
void Zako_PlayCycleSE_80054240(Zako *z) {
    u16 r;

    if (z->anim == 0) {
        if (Player_IsWithinBoxXYZ_80056ECC(z, 0x600) != 0) {
            if (z->animFrame == ((Struct80054240Entry *)z->animTable)[z->anim].start + 8) {
                r = (D_800AE9D0_rand1 * 5) + 1;
                D_800AE9D0_rand1 = r;

                if ((r >> 8) & 1) {
                    Obj_PlaySE_80055424(z, 0x70);
                } else {
                    Obj_PlaySE_80055424(z, 0x71);
                }
            }
        }
    }
}
