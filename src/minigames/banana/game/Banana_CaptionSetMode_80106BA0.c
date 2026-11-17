#include "ctx.h"
#include "banana.h"

void Banana_CaptionSetMode_80106BA0(BananaCaption *self, u8 mode) {
    // volatile: forces mode to be re-read from the struct for the test; needed for the byte match
    *(volatile u8 *)&self->mode = mode;
    if (self->mode == BANANA_CAPTION_HIGHLIGHT) {
        self->timer = 0;
        self->listPtr = self->data;
    }
}
