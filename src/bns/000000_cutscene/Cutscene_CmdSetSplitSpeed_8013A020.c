#include "ctx.h"

typedef struct Struct8013A020Arg {
    u8 unk0[4];
    u8 unk4;
} Struct8013A020Arg;

extern u8 D_8013C5F0_splitSpeed;
extern s16 D_8013C5F2_splitOffset;

void Cutscene_CmdSetSplitSpeed_8013A020(Struct8013A020Arg *cmd) {
    u8 speed = cmd->unk4;

    D_8013C5F2_splitOffset = 0;
    D_8013C5F0_splitSpeed = speed;
}
