#include "ctx.h"
#include "roomobj.h"

extern s32 func_8009800C(void);
extern s32 Cutscene_IsActive_8009B880(void);

// Waits until every level is COMPLETED (func_8009800C), then for the cutscene to end (state 1 -> 5).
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
