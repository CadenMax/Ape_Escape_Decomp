// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_PadSetActAlign_80112174
#include "ctx.h"
#include "banana.h"
#include "mini3_libpad.h"

// Declared as returning s32 (the definition returns void): the shipped code in this file needs it.
s32 PadSetActAlign_80112174(int port, int data);

extern s32 D_80118CA8_padPortIds[2];
extern u8 D_80118CB0_padActAlign[8];
extern s32 PadGetState_80111E40(s32);
extern s32 Banana_PadSetMainModeWait_80101768(BananaPad *obj, s32 a, s32 b, s32 c);

// *(i + o->state) is o->state[i] with the index added before the base, as the bytes have it
void Banana_PadCheckPort_801015A4(BananaPad *o, s32 i) {
    switch (PadGetState_80111E40(*(D_80118CA8_padPortIds + i))) {
    case 0:
        if (*(i + o->state) != 0) {
            Banana_PadSetConnected_8010180C(o, i, 0);
        }

        *(i + o->state) = 0;
        o->actAlignPending[i] = 1;
        break;
    case 2:
        if (*(i + o->state) == 0) {
            *(i + o->state) = 1;
            Banana_PadSetConnected_8010180C(o, i, 1);
        }
        break;
    case 6:
        if (*(i + o->state) == 0) {
            *(i + o->state) = 2;
        }

        if (o->actAlignPending[i] != 0 && PadSetActAlign_80112174(D_80118CA8_padPortIds[i], (int)D_80118CB0_padActAlign) != 0) {
            o->actAlignPending[i] = 0;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
        break;
    }

    if (*(i + o->state) == 2) {
        Banana_PadSetMainModeWait_80101768(o, D_80118CA8_padPortIds[i], 1, 2);
        *(i + o->state) = 3;
        Banana_PadSetConnected_8010180C(o, i, 1);
        PadSetAct_801121F4(D_80118CA8_padPortIds[i], (s32)o->motor[i], 2);
        o->actAlignPending[i] = 1;
    }
}
