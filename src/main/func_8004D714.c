#include "ctx.h"

typedef struct {
    char pad[0x20];
    s16 unk20;
    char pad2[2];
    char unk24;
} Struct_800B8D80;

typedef struct {
    char pad[0x812E];
    u16 unk812E;
    char pad2[2];
    u16 unk8132;
} SomeStruct;

extern Struct_800B8D80 D_800B8D80;
extern SomeStruct D_800EC410;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);

void func_8004D714(void) {
    D_800B8D80.unk24 = 0;
    D_800B8D80.unk20 = 0;
    Game_Transition_8005D130(0x19, D_800EC410.unk812E, D_800EC410.unk8132);
}
