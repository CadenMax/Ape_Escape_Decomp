#include "ctx.h"
typedef struct { u8 mode; u8 value; u16 pad; } Command;
extern s32 CdControlB(s32, Command *, void *);
void Cutscene_SetXAChannel_80136ED0(u8 value) {
    Command command = {1, value, 0};
    CdControlB(0xD, &command, 0);
}
