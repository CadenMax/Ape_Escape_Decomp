#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 smallMotor;                      // actuator byte 0 of PadSetAct(port, &unk2, 2) (DualShock; PadSetActAlign table 00 01 FF..): 1 while D_80135E38_vibSmallTimer runs; for the PadGetState 2 pad (PadSetAct from &unk1, 3 bytes) a D_8012EE20_vibPatterns 0/1 byte
    u8 pad3[5];
} E8;

extern u16 D_80135D0A_playerFlags;
extern s16 D_80135E2C_padState[2];
extern s32 D_80135C54_padActAlign;
extern E8 D_8016A468_padAct[];
extern s16 func_801293C0(s32);
extern void func_80129780(s32, u8 *, s32);
extern s32 func_80129700(s32, s32 *);
extern s32 func_80129738(s32, s32, s32);

void Boxing_PollPads_80113448(void) {
    s16 i;
    s16 r;
    s16 k;

    D_80135D0A_playerFlags &= 0xF0FF;
    for (i = 0; i < 2; i++) {
        k = i << 4;
        r = func_801293C0(k);
        if (r < 2) {
            D_80135E2C_padState[i] = 0;
        } else if (r == 2) {
            D_80135D0A_playerFlags |= 0x200 << (i * 2);
            func_80129780(k, &D_8016A468_padAct[i].unk1, 3);
            D_80135E2C_padState[i] = 2;
        } else if (r == 6) {
            D_80135D0A_playerFlags |= 0x100 << (i * 2);
            switch (D_80135E2C_padState[i]) {
            case 0:
                if (func_80129700(k, &D_80135C54_padActAlign)) {
                    D_80135E2C_padState[i] = 1;
                }
                func_80129780(k, &D_8016A468_padAct[i].smallMotor, 2);
                break;
            case 1:
                if (func_80129738(k, 1, 3)) {
                    D_80135E2C_padState[i] = 2;
                }
                break;
            }
        }
    }
}
