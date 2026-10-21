#include "ctx.h"

typedef struct {
    s16 x;                              // at +0x1FA + 4k: the part's vertical offset (DancerArmInput's off[k].y), not x
    s16 pad;
} Pt;

typedef struct {
    u8 pad0[0x22D];
    u8 state;                           // arm input state (+0x22D = Ent1.state)
    u8 pad22E[2];
    u8 cnt;                             // shake flips (+0x230 = Ent1.cnt)
    u8 timer;                           // frames to next flip (+0x231 = Ent1.timer)
    u8 pad232[0x6];
} Sub;

typedef struct {
    u8 pad0[0x1FA];
    Pt pts[6];
    u8 pad212[0x30];
    u8 jumpPos;                         // index into the jump tables
    u8 jumpMode;                        // 0 idle, 1 start, 2 running (Banana_DancerJump_80103F58)
    u8 pad244[4];
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
    u8 bounceState;                     // 0/1 wait for bob frame 0, 2 bobbing (Banana_DancerBounce_80103E5C)
} Obj;

extern u8 D_80118CC8_bobFrame;
extern s8 D_80115E0C_bobTable[];
extern s8 D_80115D8C_jumpBodyTable[];
extern s8 D_80115D64_jumpFeetTable[];
extern u8 D_80115DB4_jumpRumble[];

u8 Banana_DancerJump_80103F58(Obj *o, u8 flag, u8 *pkt) {
    u8 ret = o->move;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    switch (o->jumpMode) {
    case 1:
        o->jumpMode = 2;
        k = D_80115E0C_bobTable[D_80118CC8_bobFrame];
        i = 0;
        while (D_80115D8C_jumpBodyTable[i] < k) {
            i++;
        }

        o->jumpPos = i;
    case 2:
        for (k = 2; k < 4; k++) {
            o->pts[k].x = D_80115D8C_jumpBodyTable[o->jumpPos];
        }

        for (j = 4; j < 6; j++) {
            o->pts[j].x += D_80115D8C_jumpBodyTable[o->jumpPos];
        }

        for (k = 0; k < 2; k++) {
            o->pts[k].x = D_80115D64_jumpFeetTable[o->jumpPos];
        }

        i = D_80115DB4_jumpRumble[o->jumpPos];
        pkt[3] = 2;
        pkt[2] = i;

        if (++o->jumpPos == 0x1F) {
            if (flag) {
                o->jumpPos = 1;
            }
        }

        if (D_80115D8C_jumpBodyTable[o->jumpPos] == 99 || D_80115D64_jumpFeetTable[o->jumpPos] == 99) {
            o->jumpPos = 0;
            o->jumpMode = 0;

            for (v = 0; v < 2; v++) {
                ((Sub *)((u8 *)o + v * 0xB))->state = 1;
                ((Sub *)((u8 *)o + v * 0xB))->timer = 0;
                ((Sub *)((u8 *)o + v * 0xB))->cnt = 2;
            }

            o->bounceState = 0;
            ret = 0;
        }
        break;
    }

    return ret;
}
