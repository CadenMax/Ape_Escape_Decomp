#include "ctx.h"

typedef struct Unk8013F8D4 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;                           // the target scale while extending (0x2AA pulse, 0x1000 thrust; Update states 1/3 stop at it) and a countdown in states 5/6; GreatWall_ExtendPairHit only acts while it is 0x1000 and the model's scale is not 0x100, i.e. through the whole thrust, out and back
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 unkC; // 0x0C
    s16 scaleZ1;                        // z scale of the first model (Update's arr[3]), 0x100 at rest
    s16 scaleZ2;                        // z scale of the second model (Update's arr[4]), 0x100 at rest
    s16 step;                           // scale change per frame
    s16 unk14;                          // which model moves next: case 0 copies it to state (1 = first model, 3 = second); after a pulse it holds k (3 or 4) and case 5 starts the same model's thrust (3 -> state 1, else state 3); after a thrust it is set to the other model's state (3 or 1), so the two models alternate
} Unk8013F8D4;

s32 Gimmick_ExtendPairInit_8013F8D4(Unk8013F8D4 *self) {
    self->scaleZ1 = 0x100;
    self->scaleZ2 = 0x100;
    self->unk14 = 1;
    self->state = 0;
    self->unk6 = 0;
    self->step = 0;
    return 0;
}
