#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

s32 Pause_ButtonEnabled_800820C4(s32 button) {
    switch (button) {
    case 2:
        return D_800EC410_game.stageKind != 0xF;
    case 3:
        return 1;
    case 1:
        return D_800EC410_game.stageKind != 0xD;
    case 0:
        switch (D_800EC410_game.room) {
        case 0x13:
        case 0x24:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
            return 0;
        }

        return 1;
    }
}
