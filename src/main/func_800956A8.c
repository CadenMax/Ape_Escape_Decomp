#include "ctx.h"

typedef struct {
    char pad[0x812E];
    u16 unk812E;
    char pad2[2];
    u16 unk8132;
} SomeStruct;

extern SomeStruct D_800EC410;

extern s32 Game_Transition_8005D130(s32 a0, u16 a1, u16 a2);

s32 func_800956A8(void) {
    Game_Transition_8005D130(8, D_800EC410.unk812E, D_800EC410.unk8132);
    return 0;
}
