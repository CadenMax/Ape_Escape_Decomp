#include "ctx.h"
#include "roomobj.h"

extern s32 func_8009800C(void);
extern s32 Cutscene_IsActive_8009B880(void);

// Waits for func_8009800C (levelStatus == 2 on 19 of the 25 level slots, skipping 0, 7, 14, 18, 19, 23),
// then for the cutscene to end (state 1 -> 5). Probably a "stages completed" gate; no gimmick table lists it.
s32 func_8013DD64(SpawnEntry *spawn) {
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
