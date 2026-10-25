#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u8 pad0[0x84];
    u8 bufIndex;                        // double-buffer index 0/1
    u8 pad85;
    u8 r, g, b;
    u8 pad89[3];
    DRAWENV env[2];
} Obj;

extern s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b);
extern void DrawSync_8010886C(s32);

void Banana_DispClear_801012F0(Obj *o, u8 r, u8 g, u8 b) {
    RECT rc = (o->env + o->bufIndex)->clip;
    ClearImage_801089F0(&rc, r, g, b);
    DrawSync_8010886C(0);
}
