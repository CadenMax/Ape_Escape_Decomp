#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    char pad[0xC8];
    u16 unkC8;
    u16 unkCA;
} StructE55C0_16C;

extern Monkey D_800E55C0_monkeys[];

extern Game D_800EC410_game;

typedef struct {
    char pad[0x20];
    s32 unk20;
} StructB4DD4;

extern StructB4DD4 *D_800B4DD4_monkeyHeader;

// Returns animTable of monkey 0 +0xC8/+0xCA and D_800EC410_game.monkeyData + header +0x20; no callers.
void Monkey_GetBankAAndAnim25Range_80039550(s32 *outData, u16 *arg1, u16 *arg2) {
    *arg1 = ((StructE55C0_16C *)D_800E55C0_monkeys[0].animTable)->unkC8;
    *arg2 = ((StructE55C0_16C *)D_800E55C0_monkeys[0].animTable)->unkCA;
    *outData = D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->unk20;
}
