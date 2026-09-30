#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Slot8013D08C {
    char pad0[0x16];
    s16 unk16;
} Slot8013D08C;

typedef struct Arg8013D08C {
    char pad0[2];
    s16 unk2;
    char pad4[4];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg8013D08C;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Arg8013D08C *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_CountEventUpdate_8013D08C(Arg8013D08C *arg0) {
    Slot8013D08C *p;

    switch (arg0->unk2) {
    case 0:
        p = (Slot8013D08C *)((char *)D_800EC410_game.spawnEntries + arg0->unk8 * 0x18);
        if (p->unk16 > arg0->unkA && D_800EC410_game.playerMode == 8) {
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(arg0->unkE, arg0);
            Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
            arg0->unk2 = 2;
            if (D_800EC410_game.gameMode != 0x13) {
                if (arg0->unkC > 0) {
                    EventCam_Start_8004D3BC(arg0->unkC - 1);
                    D_800EC410_game.freezeFlags = 7;
                }
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
