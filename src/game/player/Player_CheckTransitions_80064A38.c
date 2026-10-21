#include "ctx.h"

typedef struct {
    u8 id;
    s8 cond;
    u8 arg;
    u8 action;
} Entry;

extern u16 D_800EC2FE_playerState;
extern s32 (*D_800B0378_playerConditions[])(void);
extern void (*D_800B048C_playerActions[])(void);
extern void Player_SetState_80064268(s32 arg0);

// Spike's state machine step. `list` holds {state, cond, next, action} entries
// sorted by state; for the current state (D_800EC2FE_playerState) the first
// entry whose condition D_800B0378_playerConditions[cond]() holds (a negative
// cond means "does not hold") switches to `next` via Player_SetState and runs
// D_800B048C_playerActions[action]().
void Player_CheckTransitions_80064A38(Entry *list) {
    s32 i;
    Entry *e;
    s32 cur;

    i = 0;
    cur = D_800EC2FE_playerState;
    // goto next: both failed conditions share the i++/continue block inside the id test; continue or a
    // separate i++ per site lays the loop out differently. Needed for the byte match
    while (1) {
        e = (Entry *)(i * 4 + (s32)list);
        if (cur < e->id)
            return;

        if (e->id != cur) {
    next:
            i++;
            continue;
        }

        if (e->cond > 0) {
            if (D_800B0378_playerConditions[e->cond]() == 0)
                goto next;
        } else {
            if (D_800B0378_playerConditions[-e->cond]() != 0)
                goto next;
        }

        Player_SetState_80064268(e->arg);

        if (e->action != 0) {
            // do/while(0): raises the action table's loop weight so it gets s4 and list s5; needed for the byte match
            do { D_800B048C_playerActions[e->action](); } while (0);
        }

        return;
    }
}
