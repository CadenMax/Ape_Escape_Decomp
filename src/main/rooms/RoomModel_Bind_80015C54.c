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

void RoomModel_Bind_80015C54(Obj *rm, Hdr *hdr) {
    u32 f;

    rm->unk0 = hdr;
    f = rm->unk0->flags;
    if (!(f & 0xF0)) {
        rm->unk4 = (u8 *)rm->unk0 + 0x18;
        rm->unkC = (u32 *)rm->unk0 + rm->unk0->unk10;
        rm->unk8 = (u32 *)rm->unk0 + rm->unk0->unk14;
        if (f & 0x300000) {
            rm->unk18 = 0;
            rm->unk1A = 0;
            if (f & 0x4000) {
                rm->unk1A = 1;
            }
            if (f & 0x8000) {
                rm->unk1A |= 2;
            }
        }
    }
}
