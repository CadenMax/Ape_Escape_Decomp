#include "ctx.h"

typedef union HalfWord {
    u32 w;
    u16 h;
} HalfWord;

typedef struct Actor {
    s8 unk00[0x28];
    HalfWord posY;                      // Zako.posY
    s8 unk2C[0x8E - 0x2C];
    u8 pathIdx;                         // Zako.pathIdx: no tilt at path points 5 and 6
    s8 unk8F[0xBE - 0x8F];
    s16 prevY;                          // posY at the end of the previous call (Init seeds it with posY); diff = posY - prevY drives the tilt
    s8 unkC0[0xD4 - 0xC0];
    s16 rotX;                           // Zako.rotX: +-10 per call toward the slope (while |rotX| < 0x71), eased back by 10 per call when diff is 0
} Actor;

void ZakoAI_Type07_TiltOnSlope_8013DBC4(Actor *a) {
    int diff;

    diff = a->posY.w - a->prevY;

    if ((u32) (a->pathIdx - 5) < 2U) {
        diff = 0;
    }

    if (diff == 0) {
        if (a->rotX > 0) {
            a->rotX -= 10;
        } else if (a->rotX < 0) {
            a->rotX += 10;
        }
    } else {
        int v;

        v = a->rotX;
        if (v < 0) {
            v = -v;
        }

        if (v < 0x71) {
            if (diff > 0) {
                a->rotX += 10;
            } else {
                a->rotX -= 10;
            }
        }
    }

    a->prevY = a->posY.h;
}
