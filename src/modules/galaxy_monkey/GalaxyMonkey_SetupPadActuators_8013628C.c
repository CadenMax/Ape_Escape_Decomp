#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayers D_8013FC38_players;

extern s32 PadSetAct(s32, u8 *, s32);
extern s32 PadInfoMode(s32, s32, s32);
extern s32 PadSetMainMode(s32, s32, s32);
extern s32 PadInfoAct(s32, s32, s32);
extern s32 PadSetActAlign(s32, u8 *);

s32 GalaxyMonkey_SetupPadActuators_8013628C(s32 mode, s32 port, s32 padid) {
    s32 i, n, t;

    if (mode == 0) {
        PadSetAct(padid, D_8013FC38_players.pl[port].motor, 2);

        for (i = 0; i < 6; i++) {
            D_8013FC38_players.pl[port].actAlign[i] = 0xFF;
        }

        D_8013FC38_players.pl[port].padFlags = 0;
        return 0;
    }

    if (!(D_8013FC38_players.pl[port].padFlags & 1)) {
        if (PadInfoMode(padid, 1, 0) != 7) {
            n = PadInfoMode(padid, 4, -1);
            for (i = 0; i < n; i++) {
                if (PadInfoMode(padid, 4, i) == 7) {
                    if (PadSetMainMode(padid, i, 3)) {
                        D_8013FC38_players.pl[port].padFlags = 1;
                    }

                    return 0;
                }
            }

            return -1;
        }

        if (PadSetMainMode(padid, PadInfoMode(padid, 3, 0), 3)) {
            D_8013FC38_players.pl[port].padFlags = 1;
        }

        return 0;
    }

    n = PadInfoAct(padid, -1, 0);
    for (i = 0; i < n; i++) {
        t = PadInfoAct(padid, i, 1);
        if (t == 1) {
            switch (PadInfoAct(padid, i, 2)) {
            case 2:
                D_8013FC38_players.pl[port].actAlign[0] = i;
                break;
            case 1:
                D_8013FC38_players.pl[port].actAlign[1] = i;
                break;
            }
        }
    }

    if (PadSetActAlign(padid, D_8013FC38_players.pl[port].actAlign)) {
        D_8013FC38_players.pl[port].padFlags |= 2;
    }

    return 0;
}
