#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    u8 align[6];
    u8 act[2];
    u8 flags;
    u8 pad1D[0x38 - 0x1D];
} Pad;

extern Pad D_8013FC38_players[];

extern s32 func_8002B90C(s32, u8 *, s32);
extern s32 func_8002B618(s32, s32, s32);
extern s32 func_8002B8C4(s32, s32, s32);
extern s32 func_8002B710(s32, s32, s32);
extern s32 func_8002B88C(s32, u8 *);

s32 GalaxyMonkey_SetupPadActuators_8013628C(s32 mode, s32 port, s32 padid) {
    s32 i, n, t;

    if (mode == 0) {
        func_8002B90C(padid, D_8013FC38_players[port].act, 2);
        for (i = 0; i < 6; i++) {
            D_8013FC38_players[port].align[i] = 0xFF;
        }
        D_8013FC38_players[port].flags = 0;
        return 0;
    }
    if (!(D_8013FC38_players[port].flags & 1)) {
        if (func_8002B618(padid, 1, 0) != 7) {
            n = func_8002B618(padid, 4, -1);
            for (i = 0; i < n; i++) {
                if (func_8002B618(padid, 4, i) == 7) {
                    if (func_8002B8C4(padid, i, 3)) {
                        D_8013FC38_players[port].flags = 1;
                    }
                    return 0;
                }
            }
            return -1;
        }
        if (func_8002B8C4(padid, func_8002B618(padid, 3, 0), 3)) {
            D_8013FC38_players[port].flags = 1;
        }
        return 0;
    }
    n = func_8002B710(padid, -1, 0);
    for (i = 0; i < n; i++) {
        t = func_8002B710(padid, i, 1);
        if (t == 1) {
            switch (func_8002B710(padid, i, 2)) {
            case 2:
                D_8013FC38_players[port].align[0] = i;
                break;
            case 1:
                D_8013FC38_players[port].align[1] = i;
                break;
            }
        }
    }
    if (func_8002B88C(padid, D_8013FC38_players[port].align)) {
        D_8013FC38_players[port].flags |= 2;
    }
    return 0;
}
