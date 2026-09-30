#include "ctx.h"

typedef struct SndMsg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SndMsg;

extern void func_80028998(SndMsg *arg0, void *arg1);

void Credits_LoadPicture_80136494(s32 arg0, s32 arg1) {
    SndMsg msg;
    u32 *p;

    p = (u32 *)0x80155000;
    if (arg0 != 0) {
        do {
            p += 2;
            p += p[0] >> 2;
            arg0--;
            p += p[0] >> 2;
        } while (arg0 != 0);
    }
    p += 2;
    msg = *(SndMsg *)((u8 *)p + 4);
    msg.unk0 = 0x1C0;
    msg.unk2 = arg1 + 0xFE;
    func_80028998(&msg, (u8 *)p + 0xC);
    p += p[0] >> 2;
    msg = *(SndMsg *)((u8 *)p + 4);
    msg.unk0 = (arg1 << 7) + 0x1C0;
    msg.unk2 = 0;
    func_80028998(&msg, (u8 *)p + 0xC);
}
