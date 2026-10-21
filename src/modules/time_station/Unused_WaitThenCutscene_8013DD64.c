#include "ctx.h"
#include "roomobj.h"

extern s32 func_8009800C(void);
extern s32 Cutscene_IsActive_8009B880(void);

// Waits for func_8009800C (1 when stageStatus == 2 on all 19 of the 25 level slots it checks, skipping 0, 7, 14, 18, 19, 23),
// then for the cutscene to end (state 1 -> 5). No mechanism table in this module lists it.
s32 Unused_WaitThenCutscene_8013DD64(Mechanism *spawn) {
    switch (spawn->state) {
    case 0:
        if (func_8009800C()) {
            spawn->state = 1;
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            spawn->state = 5;
        }
        break;
    case 2:
        break;
    }

    return 0;
}
