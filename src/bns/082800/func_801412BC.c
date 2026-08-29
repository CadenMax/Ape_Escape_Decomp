#include "ctx.h"

typedef struct Unk801412BC {
    s8 unk00[0x80];
    s8 unk80;
} Unk801412BC;

extern s32 func_80140FA0(Unk801412BC *arg0);
extern void func_80141290(Unk801412BC *arg0);

s32 func_801412BC(Unk801412BC *arg0) {
    if (func_80140FA0(arg0) == 0) {
        func_80141290(arg0);
        arg0->unk80 = 1;
        return 1;
    }
    return 0;
}
