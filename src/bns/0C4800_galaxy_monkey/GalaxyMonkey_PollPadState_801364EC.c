#include "ctx.h"
#include "galaxymonkey.h"

typedef struct {
    u8 status;                          // PadRecv.status: 0xFF = no controller
    u8 id;                              // PadRecv.id: terminal type, 0x73 = analog
    u8 pad[0x20];
} Struct22;

extern GalaxyPlayers D_8013FC38_players;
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
            if (D_800E5390_padBufs[i].id != 0x73) {
                D_800E5390_padBufs[i].status = 0xFF;
                D_800E5390_padBufs[i].id = 0;
            }
            break;
        case 1:
            if (!(D_8013FC38_players.pl[i].padFlags & 1)) {
                GalaxyMonkey_SetupPadActuators_8013628C(0, i, idx);
            }
            break;
        case 6:
            if (D_8013FC38_players.pl[i].padFlags != 3) {
                GalaxyMonkey_SetupPadActuators_8013628C(1, i, idx);
            }
            break;
        }
    }
}
