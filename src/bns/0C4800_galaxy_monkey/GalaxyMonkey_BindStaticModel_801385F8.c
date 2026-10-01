#include "ctx.h"
typedef struct { u8 pad[0x10]; u16 unk10; u16 pad12; u16 unk14; u16 pad16; } Hdr;
typedef struct { Hdr *unk0; Hdr *unk4; u32 *unk8; u32 *unkC; } Out;
void GalaxyMonkey_BindStaticModel_801385F8(Out *out, Hdr *h) {
    out->unk0 = h;
    out->unk4 = h + 1;
    out->unkC = (u32 *)out->unk0 + out->unk0->unk10;
    out->unk8 = (u32 *)out->unk0 + out->unk0->unk14;
}
