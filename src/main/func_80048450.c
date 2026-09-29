#include "ctx.h"

typedef struct {
    u8 pad[0x32];
    u8 unk32;
} Struct800E6990;

extern Struct800E6990 D_800E6990_cameraCtl;

void func_80048450(void) {
    if (D_800E6990_cameraCtl.unk32 == 1) {
        D_800E6990_cameraCtl.unk32 = 0;
    }
}
