#include "ctx.h"

typedef struct {
    u8 unk0[4];
    u8 cnt;                             // shake flips (Ent1.cnt), reset to 2
    u8 unk5[6];
} SubA;

typedef struct {
    u8 unk0[5];
    s16 unk6[3];
    u8 count;                           // frames left (Swing.count)
} SubB;

typedef struct {
    u8 pad0[0x210];
    SubB swing[2];                      // two arm-move blocks, 0xE bytes each (Banana_DancerArmRotate_80104DD4 Swing)
    SubA blink[2];                      // two arm-input blocks, 11 bytes each (Banana_DancerArmUpdate_801046C4 Blink)
    u8 pad242;
    u8 jumpMode;                        // 0 idle, 1 start, 2 running (Banana_DancerJump_80103F58)
    u8 pad244;
    u8 seq0Mode;                        // Banana_DancerLiftFoot_8010415C seq[0].mode: 1 start, 2 stepping footLiftTable, 0 done
    u8 pad246;
    u8 seq1Mode;                        // Banana_DancerLiftFoot_8010415C seq[1].mode: 1 start, 2 stepping footLiftTable, 0 done
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
    u8 bounceState;                     // 0/1 wait for bob frame 0, 2 bobbing (Banana_DancerBounce_80103E5C)
} Obj;

extern u8 D_80118CC8_bobFrame;

void Banana_DancerReset_801026C0(Obj *obj) {
    s32 i;

    obj->move = 0;
    obj->bounceState = 0;
    D_80118CC8_bobFrame = 0;
    obj->jumpMode = 0;
    obj->seq0Mode = 0;
    obj->seq1Mode = 0;

    for (i = 0; i < 2; i++) {
        obj->blink[i].unk0[0] = 0;
        obj->blink[i].unk0[1] = 0;
        obj->blink[i].unk0[2] = 0;
        obj->blink[i].unk0[3] = 0;
        obj->blink[i].cnt = 2;
        obj->blink[i].unk5[0] = 0;
        obj->blink[i].unk5[1] = 0;
        obj->blink[i].unk5[2] = 0;
        obj->blink[i].unk5[3] = 0;
        obj->blink[i].unk5[4] = 0;
        obj->blink[i].unk5[5] = 0;
        obj->swing[i].unk0[0] = 0;
        obj->swing[i].unk0[1] = 0;
        obj->swing[i].unk0[2] = 0;
        obj->swing[i].unk0[3] = 0;
        obj->swing[i].unk0[4] = 0;
        obj->swing[i].unk6[0] = 0;
        obj->swing[i].unk6[1] = 0;
        obj->swing[i].unk6[2] = 0;
        obj->swing[i].count = 0;
    }
}
