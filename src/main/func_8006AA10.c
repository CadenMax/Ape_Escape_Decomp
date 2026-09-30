#include "ctx.h"

// // Resets the particle pools used by the effects code (Effect_ClearDebris_80071158, func_8006FEB4, Effect_ClearZigzags_80070BA8, func_8006DB28, func_8006EDAC, func_8006E08C). Called by func_80069560.
void func_8006AA10(void) {
    Effect_ClearDebris_80071158();
    func_8006FEB4();
    Effect_ClearZigzags_80070BA8();
    func_8006DB28();
    func_8006EDAC();
    func_8006E08C();
}
