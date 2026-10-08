#include "ctx.h"

extern struct { char pad[0x812E]; unsigned short unk812E; } D_800EC410_game;

typedef void (*Func)(int);

extern Func D_80141390_specterFactoryTankCams[];
extern Func D_8014440C_tvTowerTankCams[];

// playerMode 1 (riding the kind-1 stage object) camera: calls D_80141390_specterFactoryTankCams[idx] (room 0x38) or D_8014440C_tvTowerTankCams[idx] (room 0x42), the bns 078000 / 082800 modules' tables, with arg.
// Callers pass only idx and arg: tbl is never passed, so in any other room the call goes through whatever a2 holds.
void Camera_CallStageObjHook_8004B5B0(int idx, int arg, Func *tbl) {
    if (D_800EC410_game.unk812E == 0x38) {
        tbl = D_80141390_specterFactoryTankCams;
    } else if (D_800EC410_game.unk812E == 0x42) {
        tbl = D_8014440C_tvTowerTankCams;
    }
    tbl[idx](arg);
}
