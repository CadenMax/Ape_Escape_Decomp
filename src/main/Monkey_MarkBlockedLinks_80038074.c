#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0xC];
} UnkB4DC0;

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern s32 Monkey_CanTakeLink_80037EAC(s16, s32);

void Monkey_MarkBlockedLinks_80038074(s16 node) {
    Monkey *m;
    u8 *q;
    s32 i;
    s32 count;

    m = D_800B4DC8_curMonkey;
    // q is the monkey shifted by i bytes, so these are m->nodeBlocked[i]
    // (indexing nodeBlocked directly changes the address arithmetic)
    i = 0x31;
    q = (u8 *)m + i;
    do {
        ((Monkey *)q)->nodeBlocked[0] = 0;
        q--;
    } while (--i >= 0);
    count = D_800B4DC0_monkeyNodes[node].unkB;
    for (i = 0; i < count; i++) {
        if (Monkey_CanTakeLink_80037EAC(node, Monkey_NodeLink_8003388C(node, i)) == 0) {
            q = (u8 *)m + i;
            ((Monkey *)q)->nodeBlocked[0] = 1;
        }
    }
}
