#include "ctx.h"

typedef struct Struct8013A020Arg {
    u8 unk0[4];
    u8 unk4;
} Struct8013A020Arg;

extern u8 D_8013C5F0;
extern s16 D_8013C5F2;

void Cutscene_CmdSetSplitSpeed_8013A020(Struct8013A020Arg *arg0) {
    u8 temp = arg0->unk4;

    D_8013C5F2 = 0;
    D_8013C5F0 = temp;
}
