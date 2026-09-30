#include "ctx.h"

typedef struct {
    u32 flags;
    u8 pad4[0xC];
    u16 unk10;
    u8 pad12[2];
    u16 unk14;
} Hdr;

typedef struct {
    Hdr *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    u8 pad10[8];
    s16 unk18;
    u16 unk1A;
} Obj;

void RoomModel_Bind_80015C54(Obj *arg0, Hdr *arg1) {
    u32 f;

    arg0->unk0 = arg1;
    f = arg0->unk0->flags;
    if (!(f & 0xF0)) {
        arg0->unk4 = (u8 *)arg0->unk0 + 0x18;
        arg0->unkC = (u32 *)arg0->unk0 + arg0->unk0->unk10;
        arg0->unk8 = (u32 *)arg0->unk0 + arg0->unk0->unk14;
        if (f & 0x300000) {
            arg0->unk18 = 0;
            arg0->unk1A = 0;
            if (f & 0x4000) {
                arg0->unk1A = 1;
            }
            if (f & 0x8000) {
                arg0->unk1A |= 2;
            }
        }
    }
}
