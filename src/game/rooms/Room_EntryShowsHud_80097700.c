#include "ctx.h"

extern s16 D_800B3978_entryShowsHud;

// Returns D_800B3978_entryShowsHud: Stage_EnterRoom sets 1; Room_RestoreStateOnEnter_800973C0 sets 0 for transition request 2 (room entered) and 1 otherwise (also 1 from room 0x45 into a level's first room). Transition_StageStartUpdate shows the lives and monkey panels and the cookies only when it is set.
s16 Room_EntryShowsHud_80097700(void) {
    return D_800B3978_entryShowsHud;
}
