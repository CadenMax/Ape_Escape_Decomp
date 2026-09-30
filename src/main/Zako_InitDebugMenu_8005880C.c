#include "ctx.h"

typedef struct UnkAF670 {
    u8 unk0[0x24];
} UnkAF670;

extern UnkAF670 D_800AF670[];
extern UnkAF670 *D_800B0184;
extern u8 D_800E78A4_zakoMask[];

extern void func_8007D29C(void *, void *, s32);
extern void func_8007D240(void *, void *, s32);
extern void func_8007D2FC(void *, void *);
extern void Zako_DebugSetLife_800587BC(void);

void Zako_InitDebugMenu_8005880C(void) {
    UnkAF670 *p;
    u8 *t;

    p = D_800AF670;
    t = D_800E78A4_zakoMask;
    D_800B0184 = p;
    func_8007D29C(p++, &t[0], 0);
    func_8007D240(p++, &t[1], 0);
    p++;
    func_8007D240(p++, &t[2], 0);
    func_8007D240(p++, &t[3], 0);
    func_8007D240(p++, &t[7], 0);
    func_8007D240(p++, &t[13], 0);
    func_8007D240(p, &t[4], 0);
    func_8007D2FC(p++, Zako_DebugSetLife_800587BC);
    func_8007D240(p++, &t[10], 0);
    func_8007D240(p++, &t[12], 3);
    func_8007D240(p++, &t[11], 0);
    p++;
    func_8007D240(p++, &t[5], 0);
    func_8007D240(p++, &t[6], 0);
    func_8007D240(p++, &t[8], 0);
    func_8007D240(p, &t[9], 0);
}
