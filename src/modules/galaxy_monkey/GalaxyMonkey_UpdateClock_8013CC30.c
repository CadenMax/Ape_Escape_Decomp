#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayState D_8013F420_playState;
extern GalaxyPlayers D_8013FC38_players;

extern void GalaxyMonkey_DrawSegmentDigit_8013CAD4(s32, s32, s32, s32);

void GalaxyMonkey_UpdateClock_8013CC30(void) {
    s32 frames;
    s32 val;

    frames = D_8013F420_playState.clock;
    if (frames < 0) {
        return;
    }

    if (D_8013F420_playState.delay > 0) {
        return;
    }

    val = frames / 3000;
    GalaxyMonkey_DrawSegmentDigit_8013CAD4(val / 10, 0xF8, 0xC4, 2);
    GalaxyMonkey_DrawSegmentDigit_8013CAD4(val % 10, 0x10A, 0xC4, 2);
    GalaxyMonkey_DrawSegmentDigit_8013CAD4(0xA, 0x11C, 0xC4, 2);

    val = (frames / 50) - (val * 60);
    GalaxyMonkey_DrawSegmentDigit_8013CAD4(val / 10, 0x12E, 0xC4, 2);
    GalaxyMonkey_DrawSegmentDigit_8013CAD4(val % 10, 0x140, 0xC4, 2);

    if (frames > 0) {
        D_8013F420_playState.clock = frames - 1;
        return;
    }

    D_8013F420_playState.clock = -1;

    if (D_8013FC38_players.pl[0].state != 0) {
        D_8013FC38_players.pl[0].lives = D_8013FC38_players.pl[0].lives + 1;
    }

    if (D_8013FC38_players.pl[1].state != 0) {
        D_8013FC38_players.pl[1].lives = D_8013FC38_players.pl[1].lives + 1;
    }

    D_8013FC38_players.pl[0].state = 0;
    D_8013FC38_players.pl[1].state = 0;
}
