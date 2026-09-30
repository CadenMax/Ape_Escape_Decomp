#include "ctx.h"
extern s16 D_80141BBC;
extern s32 *D_80141BB4;
extern s32 D_80141BB0;
s32 MemCard_ThreadVSync_80141B64(void) {
    if (D_80141BBC != 0) {
        *D_80141BB4 = D_80141BB0;
    }
    return 0;
}
