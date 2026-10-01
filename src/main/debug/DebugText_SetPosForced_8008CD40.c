#include "ctx.h"

// Pass-through to DebugText_SetPos_8008C4A0 with the caller's a0/a1; DebugMinigameMenu_Update, SoundTest_MainMenu and Title_DebugOptionMenu call it.
void DebugText_SetPosForced_8008CD40(void) {
    DebugText_SetPos_8008C4A0();
}
