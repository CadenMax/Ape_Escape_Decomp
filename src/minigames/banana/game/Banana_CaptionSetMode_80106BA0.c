#include "ctx.h"

typedef struct S_80106BA0 {
    char pad0[0x2C54];
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    s32 listPtr;                        // cursor into the count list (-1 = end); mode 0 reveals that many glyphs, mode 1 highlights them
    u8 mode;                            // 0 reveal, 1 highlight (Banana_CaptionSetMode_80106BA0)
    char pad2C5D[3];
    u8 timer;                           // frames to the next list step (0x30 reload)
} S_80106BA0;

void Banana_CaptionSetMode_80106BA0(S_80106BA0 *self, u8 mode) {
    // volatile: forces mode to be re-read from the struct for the test; needed for the byte match
    *(volatile u8 *)&self->mode = mode;
    if (self->mode == 1) {
        self->timer = 0;
        self->listPtr = self->data;
    }
}
