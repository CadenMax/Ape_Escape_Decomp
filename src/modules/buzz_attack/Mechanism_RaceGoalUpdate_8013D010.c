#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "monkey.h"

extern Game D_800EC410_game;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern Monkey D_800E55C0_monkeys[8];

extern void Game_Transition_8005D130(s32, s32, s32);
// Declared with an s16 index: the call sign-extends i (sll/sra), while the definition takes s32.
extern s32 BuzzAttack_AddMonkeyHitShapes_8013D290(s32, s16);

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Race goal box (centre unk8/unkC, half sizes unkE/unk10). State 0: Spike inside -> state 1, entrance 2,
// Game_Transition(0x12) and kind-0xF shapes on every state-4 monkey; else a state-4 monkey inside -> state 2,
// unk14 = its index, kind-0xE shape on it. State 1 repeats the 0xF shapes every frame; states 2/3 the 0xE
// shape on monkey unk14, and in state 2 Spike reaching the box -> state 3, Game_Transition(0x1A).
s32 Mechanism_RaceGoalUpdate_8013D010(Mechanism *s) {
    Monkey *m;
    s32 i;

    switch (s->state) {
    case 0:
        if (ABS(D_800EC2CC_playerPosZ - s->unkC) < s->unk10 && ABS(D_800EC2C4_playerPosX - s->unk8) < s->unkE) {
            s->state = 1;
            D_800EC410_game.entrance = 2;
            Game_Transition_8005D130(0x12, D_800EC410_game.room, 2);
            BuzzAttack_AddMonkeyHitShapes_8013D290(0xF, -1);
            break;
        }

        for (i = 0; i < 8; i++) {
            m = &D_800E55C0_monkeys[i];
            if (m->state == 4 && ABS(m->posZ - s->unkC) < s->unk10 && ABS(m->posX - s->unk8) < s->unkE) {
                s->state = 2;
                s->unk14 = i;
                BuzzAttack_AddMonkeyHitShapes_8013D290(0xE, i);
                break;
            }
        }
        break;
    case 1:
        BuzzAttack_AddMonkeyHitShapes_8013D290(0xF, -1);
        break;
    case 2:
        if (ABS(D_800EC2CC_playerPosZ - s->unkC) < s->unk10 && ABS(D_800EC2C4_playerPosX - s->unk8) < s->unkE) {
            s->state = 3;
            Game_Transition_8005D130(0x1A, D_800EC410_game.room, D_800EC410_game.entrance);
        }
    case 3:
        BuzzAttack_AddMonkeyHitShapes_8013D290(0xE, s->unk14);
        break;
    }

    return 0;
}
