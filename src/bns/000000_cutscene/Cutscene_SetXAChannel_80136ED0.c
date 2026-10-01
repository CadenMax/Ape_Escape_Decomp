#include "ctx.h"
typedef struct { u8 mode; u8 value; u16 pad; } Command;
extern s32 func_8002431C(s32, Command *, void *);
void Cutscene_SetXAChannel_80136ED0(u8 value) {
    Command command = {1, value, 0};
    func_8002431C(0xD, &command, 0);
}
