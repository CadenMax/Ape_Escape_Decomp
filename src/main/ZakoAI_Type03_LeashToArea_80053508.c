#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);
extern void ZakoAI_Type03_EnterGoHome_80052EF4(Zako *arg0);

// ZakoAI type 0x03: go home (state 5) when outside the area unless in states 5/10/11/12
void ZakoAI_Type03_LeashToArea_80053508(Zako *arg0) {
    u8 temp_v1;

    if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
        temp_v1 = arg0->state;
        if ((temp_v1 != 5) && (temp_v1 != 0xA) && (temp_v1 != 0xB) && (temp_v1 != 0xC)) {
            ZakoAI_Type03_EnterGoHome_80052EF4(arg0);
            arg0->turnSpeed = 0x5B;
        }
    }
}
