#include "ctx.h"

typedef struct {
    u8 unk00[0x1C];
    u8 unk1C;
    u8 pad[0x1B];
} Struct38;

typedef struct {
    u8 unk00;
    u8 unk01;
    u8 pad[0x20];
} Struct22;

extern Struct38 D_8013FC38_players[];
extern Struct22 D_800E5390_padBufs[];
extern s32 func_8002B54C(s32);
extern void GalaxyMonkey_SetupPadActuators_8013628C(s32, s32, s32);

void GalaxyMonkey_PollPadState_801364EC(void) {
    s32 i;
    s32 idx;
    s32 r;

    for (i = 0; i < 2; i++) {
        idx = i * 0x10;
        r = func_8002B54C(idx);
        switch (r) {
        case 0:
            GalaxyMonkey_SetupPadActuators_8013628C(0, i, idx);
            break;
        case 2:
            if (D_800E5390_padBufs[i].unk01 != 0x73) {
                D_800E5390_padBufs[i].unk00 = 0xFF;
                D_800E5390_padBufs[i].unk01 = 0;
            }
            break;
        case 1:
            if (!(D_8013FC38_players[i].unk1C & 1)) {
                GalaxyMonkey_SetupPadActuators_8013628C(0, i, idx);
            }
            break;
        case 6:
            if (D_8013FC38_players[i].unk1C != 3) {
                GalaxyMonkey_SetupPadActuators_8013628C(1, i, idx);
            }
            break;
        }
    }
}
