#include "ctx.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x14];
} UnkB4DC0;

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0x94 - 0x79];
    s16 unk94;
    u8 pad96[0xEC - 0x96];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x218 - 0xF6];
    s32 unk218;
    u8 pad21C[0x228 - 0x21C];
    u32 unk228;
    u8 pad22C[0x248 - 0x22C];
    u32 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DC0 *D_800B4DC0;

extern void func_80035A10(void);
extern void func_8003583C(void);
extern void func_80035FDC(void);
extern void func_80035FAC(void);
extern s32 func_80033240(s32 a);
extern void func_8003603C(void);
extern u16 func_80032E50(void);
extern void func_80035F3C(void);
extern void func_80035F74(void);
extern void func_80035A9C(void);
extern void func_80036984(void);
extern void func_800360F8(void);
extern void func_8003614C(void);
extern s32 func_80033A0C(void);
extern s32 func_80033C54(void);

u8 func_80036CF0(void) {
    UnkB4DC8 *p;
    u32 flags;
    u16 rnd;
    u8 ret;
    u8 c;

    p = D_800B4DC8_curMonkey;
    ret = 1;
    if ((p->unk248 >> 22) & 1) {
        return 0;
    }
    flags = p->unk228;
    if (flags & 0x100) {
        func_80035A10();
    } else if ((flags & 0x800) && (D_800B4DC0[p->unkF4].unk0 & 0x200)) {
        func_8003583C();
    } else {
        p = D_800B4DC8_curMonkey;
        flags = p->unk228;
        if (flags & 0x20) {
            func_80035FDC();
        } else if (flags & 0x20000) {
            func_80035FAC();
        } else if (flags & 8) {
            func_80033240(10);
        } else if (flags & 4) {
            func_8003603C();
        } else if (flags & 0x10) {
            if (p->unk94 <= 0) {
                rnd = func_80032E50() % 100;
                if (rnd < 100) {
                    func_80035F3C();
                } else {
                    func_80035F74();
                }
            } else {
                func_80035F74();
            }
        } else if (flags & 1) {
            func_80035A9C();
        } else if (flags & 0x10000) {
            func_80036984();
        } else if (flags & 0x800000) {
            func_800360F8();
        } else if ((flags & 0x1000000) && p->unk78 == 0x3D) {
            func_8003614C();
        } else {
            if (D_800B4DC8_curMonkey->unk78 == 3 && func_80033A0C() == 0) {
                rnd = func_80032E50() % 100;
                if (rnd < 10 &&
                    (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 1) ||
                     !(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 1)) &&
                    (u32)(D_800B4DC8_curMonkey->unk218 - 300) < 501) {
                    func_80035A9C();
                } else {
                    ret = 0;
                }
            } else {
                ret = 0;
            }
        }
    }
    if (ret != 0 && func_80033C54() == 0) {
        c = D_800B4DC8_curMonkey->unk78;
        if (c != 9 && c != 0x1A && c != 0x35 &&
            !(D_800B4DC8_curMonkey->unk228 & 0x200) && func_80033A0C() == 0) {
            D_800B4DC8_curMonkey->unkEC = -1;
        }
    }
    return ret;
}
