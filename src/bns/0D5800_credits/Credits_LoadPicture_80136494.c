#include "ctx.h"

typedef struct SndMsg {
    s16 x;                              // RECT.x (LoadImage)
    s16 y;                              // RECT.y (LoadImage)
    s16 w;                              // RECT.w (LoadImage)
    s16 h;                              // RECT.h (LoadImage)
} SndMsg;

extern void func_80028998(SndMsg *arg0, void *arg1);

void Credits_LoadPicture_80136494(s32 index, s32 slot) {
    SndMsg msg;
    u32 *p;

    p = (u32 *)0x80155000;
    if (index != 0) {
        do {
            p += 2;
            p += p[0] >> 2;
            index--;
            p += p[0] >> 2;
        } while (index != 0);
    }
    p += 2;
    msg = *(SndMsg *)((u8 *)p + 4);
    msg.x = 0x1C0;
    msg.y = slot + 0xFE;
    func_80028998(&msg, (u8 *)p + 0xC);
    p += p[0] >> 2;
    msg = *(SndMsg *)((u8 *)p + 4);
    msg.x = (slot << 7) + 0x1C0;
    msg.y = 0;
    func_80028998(&msg, (u8 *)p + 0xC);
}
