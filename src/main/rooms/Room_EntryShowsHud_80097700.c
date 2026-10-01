#include "ctx.h"

extern s16 D_800B3978_entryShowsHud;

// Returns D_800B3978_entryShowsHud: 1 after Level_EnterRoom or a room change not through a door (Room_RestoreStateOnEnter_800973C0); Transition_StageStartUpdate shows the lives/monkey HUD panels only when it is set.
s16 Room_EntryShowsHud_80097700(void) {
    return D_800B3978_entryShowsHud;
}
