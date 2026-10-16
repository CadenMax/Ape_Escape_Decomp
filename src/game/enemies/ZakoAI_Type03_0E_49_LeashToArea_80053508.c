#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);
extern void ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(Zako *arg0);

// ZakoAI types 0x03/0x0E/0x49: go home (state 5) when outside the area unless in states 5/10/11/12
void ZakoAI_Type03_0E_49_LeashToArea_80053508(Zako *z) {
    u8 state;

    if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
        state = z->state;
        if ((state != 5) && (state != 0xA) && (state != 0xB) && (state != 0xC)) {
            ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(z);
            z->turnSpeed = 0x5B;
        }
    }
}
