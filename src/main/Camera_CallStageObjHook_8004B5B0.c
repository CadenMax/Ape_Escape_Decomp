#include "ctx.h"

extern struct { char pad[0x812E]; unsigned short unk812E; } D_800EC410_game;

typedef void (*Func)(int);

extern Func D_80141390[];
extern Func D_8014440C[];

// // playerMode 1 (riding the kind-1 stage object) camera: calls D_80141390[idx] (room 0x38) or D_8014440C[idx] (room 0x42), the bns 078000 / 082800 modules' tables, with arg1.
void Camera_CallStageObjHook_8004B5B0(int idx, int arg1, Func *tbl) {
    if (D_800EC410_game.unk812E == 0x38) {
        tbl = D_80141390;
    } else if (D_800EC410_game.unk812E == 0x42) {
        tbl = D_8014440C;
    }
    tbl[idx](arg1);
}
