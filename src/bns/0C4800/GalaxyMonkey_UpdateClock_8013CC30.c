#include "ctx.h"

typedef struct {
    u8 pad00[0x18];
    s32 unk18;
    s32 unk1C;
} StructA;

typedef struct {
    u8 pad00[0x1D];
    u8 unk1D;
    u8 pad1E[0x22];
    u16 unk40;
    u8 pad42[0x13];
    u8 unk55;
    u8 pad56[0x22];
    u16 unk78;
} StructB;

extern StructA D_8013F420_playState;
extern StructB D_8013FC38_players;

extern void GalaxyMonkey_DrawSegmentDigit_8013CAD4(s32, s32, s32, s32);

void GalaxyMonkey_UpdateClock_8013CC30(void) {
    s32 frames;
    s32 val;

    frames = D_8013F420_playState.unk18;
    if (frames < 0) {
        return;
    }
    if (D_8013F420_playState.unk1C > 0) {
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
        D_8013F420_playState.unk18 = frames - 1;
        return;
    }

    D_8013F420_playState.unk18 = -1;
    if (D_8013FC38_players.unk1D != 0) {
        D_8013FC38_players.unk40 = D_8013FC38_players.unk40 + 1;
    }
    if (D_8013FC38_players.unk55 != 0) {
        D_8013FC38_players.unk78 = D_8013FC38_players.unk78 + 1;
    }
    D_8013FC38_players.unk1D = 0;
    D_8013FC38_players.unk55 = 0;
}
