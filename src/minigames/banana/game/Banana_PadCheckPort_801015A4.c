#include "ctx.h"

typedef struct {
    s32 state[19];
    u8 pad4C[2];
    u8 actAlignPending[2];              // 1 = PadSetActAlign still to be sent for this port
    s16 motor[2];                       // PadSetAct actuator bytes per port (2 bytes)
} Obj;

extern s32 D_80118CA8_padPortIds[2];
extern u8 D_80118CB0_padActAlign[8];
extern s32 PadGetState_80111E40(s32);
extern void Banana_PadSetConnected_8010180C(Obj *, s32, s32);
extern s32 PadSetActAlign_80112174(s32, u8 *);
extern s32 Banana_PadSetMainModeWait_80101768(void *obj, s32 a, s32 b, s32 c);
extern void PadSetAct_801121F4(s32, s16 *, s32);

void Banana_PadCheckPort_801015A4(Obj *o, s32 i) {
    switch (PadGetState_80111E40(*(D_80118CA8_padPortIds + i))) {
    case 0:
        if (((s32 *)o)[i] != 0) {
            Banana_PadSetConnected_8010180C(o, i, 0);
        }

        ((s32 *)o)[i] = 0;
        o->actAlignPending[i] = 1;
        break;
    case 2:
        if (((s32 *)o)[i] == 0) {
            ((s32 *)o)[i] = 1;
            Banana_PadSetConnected_8010180C(o, i, 1);
        }
        break;
    case 6:
        if (((s32 *)o)[i] == 0) {
            ((s32 *)o)[i] = 2;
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

    if (((s32 *)o)[i] == 2) {
        Banana_PadSetMainModeWait_80101768(o, D_80118CA8_padPortIds[i], 1, 2);
        ((s32 *)o)[i] = 3;
        Banana_PadSetConnected_8010180C(o, i, 1);
        PadSetAct_801121F4(D_80118CA8_padPortIds[i], &o->motor[i], 2);
        o->actAlignPending[i] = 1;
    }
}
