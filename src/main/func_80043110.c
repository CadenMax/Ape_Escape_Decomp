#include "ctx.h"

typedef struct {
    u8 unk0[0x24];
} UnkAED6C;

typedef struct {
    u8 pad0[0x7C];
    u8 unk7C;
    u8 pad7D[0x1D3];
} UnkE55C0;

extern UnkAED6C D_800AED6C[];
extern UnkE55C0 D_800E55C0_monkeys[];
extern void *D_800B4E04;
extern u8 *D_800B4DB0;

extern void func_8007D240(void *, void *, s32);
extern void func_8007D2F0(void *, s32, s32);
extern void func_8007D2FC(void *, void *);
extern void func_8007D304(void *, s32);
extern int func_80043378(void);

void func_80043110(s32 arg0) {
    UnkAED6C *p;
    UnkE55C0 *e;
    s32 i;
    void *fn;

    e = &D_800E55C0_monkeys[arg0];
    p = D_800AED6C;
    fn = (void *)func_80043378;

    func_8007D240(p, D_800B4E04, 0);
    func_8007D2F0(p, 0, 7);
    func_8007D2FC(p++, fn);
    p++;
    for (i = 0; i < 8; p++, i++) {
        func_8007D240(p, &((s16 *)(D_800B4DB0 + e->unk7C * 0x88))[i + 6], 1);
        func_8007D304(p, 0xA);
    }
    p++;
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 2, 1);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 4, 1);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x1E, 0);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x26, 0);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x2E, 0);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x3E, 0);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x36, 0);
    func_8007D240(p++, D_800B4DB0 + e->unk7C * 0x88 + 0x56, 0);
}
