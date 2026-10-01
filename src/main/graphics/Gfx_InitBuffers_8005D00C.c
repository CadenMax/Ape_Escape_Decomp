#include "ctx.h"

typedef struct {
    u8 unk0[0x16];
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C[0x40];
    u8 unk5C[8];
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    u8 unk6C;
    u8 unk6D[0x4074 - 0x6D];
    void *unk4074;
} Unk4078;

typedef struct {
    u8 unk0[0x10];
    Unk4078 subs[2];
} UnkHdr;

extern Unk4078 D_800EC420_gameDb[2];

extern void func_8002FAF0(s32, s32);
extern void func_8002B2A0(void *, s32, s32, s32, s32);
extern void func_8002B360(void *, s32, s32, s32, s32);
extern void func_80028654(s32);

s32 Gfx_InitBuffers_8005D00C(void) {
    UnkHdr *hdr;
    Unk4078 *p0;
    Unk4078 *p1;

    func_8002FAF0(0xC0, 0x80);

    p0 = &D_800EC420_gameDb[0];
    p1 = &D_800EC420_gameDb[1];
    hdr = (UnkHdr *)((u8 *)p0 - 0x10);

    func_8002B2A0(p0, 0, 0, 0x180, 0x100);
    func_8002B2A0(p1, 0, 0x100, 0x180, 0x100);
    func_8002B360(p0->unk5C, 0, 0x100, 0x180, 0x100);
    func_8002B360(p1->unk5C, 0, 0, 0x180, 0x100);

    hdr->subs[0].unk16 = hdr->subs[1].unk16 = 1;
    hdr->subs[0].unk64 = hdr->subs[1].unk64 = 4;
    hdr->subs[0].unk66 = hdr->subs[1].unk66 = 0x14;
    hdr->subs[0].unk18 = hdr->subs[1].unk18 = 0;
    hdr->subs[0].unk6C = hdr->subs[1].unk6C = 0;
    hdr->subs[0].unk6A = hdr->subs[1].unk6A = 0x100;
    hdr->subs[0].unk4074 = (void *)0x801A8000;
    hdr->subs[1].unk4074 = (void *)0x801D0000;
    p0->unk19 = 0;
    p0->unk1A = 0;
    p0->unk1B = 0;
    p1->unk19 = 0;
    p1->unk1A = 0;
    p1->unk1B = 0;
    func_80028654(1);
    return 0;
}
