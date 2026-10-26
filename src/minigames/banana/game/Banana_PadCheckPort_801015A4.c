#include "ctx.h"
#include "banana.h"

extern s32 D_80118CA8_padPortIds[2];
extern u8 D_80118CB0_padActAlign[8];
extern s32 PadGetState_80111E40(s32);
extern void Banana_PadSetConnected_8010180C(BananaPad *, s32, s32);
extern s32 PadSetActAlign_80112174(s32, u8 *);
extern s32 Banana_PadSetMainModeWait_80101768(BananaPad *obj, s32 a, s32 b, s32 c);
extern void PadSetAct_801121F4(s32, u8 *, s32);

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

        if (o->actAlignPending[i] != 0 && PadSetActAlign_80112174(D_80118CA8_padPortIds[i], D_80118CB0_padActAlign) != 0) {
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
        PadSetAct_801121F4(D_80118CA8_padPortIds[i], o->motor[i], 2);
        o->actAlignPending[i] = 1;
    }
}
