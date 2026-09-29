#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 pad00[0xAC];
    s16 unkAC;
    u8 padAE[0xE4 - 0xAE];
} Unk800E6A20;

typedef struct Actor8013 {
    u8 pad00[0x44];
    s16 unk44;
    u8 pad46[0x80 - 0x46];
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 pad85[0x94 - 0x85];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0xC8 - 0x9A];
    u8 unkC8;
    u8 unkC9;
    s8 unkCA;
    u8 padCB[0xE0 - 0xCB];
    u32 unkE0;
} Actor8013;

extern Unk800E6A20 D_800E6A20_zako[];

extern void func_8013EA8C(Actor8013 *);
extern void func_80058154(Actor8013 *, s16);
extern void func_8013EA38(Actor8013 *);
extern void func_8013E994(Actor8013 *);
extern void func_8013E7D8(Actor8013 *);
extern void func_8013EB8C(Actor8013 *);
extern s32 Obj_Countdown_800558AC(Actor8013 *, s32);
extern s32 func_8013EBE8(Actor8013 *, Unk800E6A20 *);
extern void func_8013E934(Actor8013 *, Unk800E6A20 *);
extern void func_8013E82C(Actor8013 *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_8013EC54(Actor8013 *arg0) {
    Unk800E6A20 *ptr;
    s16 ang;
    s32 rem;
    u8 cnt;

    ptr = &D_800E6A20_zako[arg0->unkCA];
    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8013EA8C(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        func_8013EA38(arg0);
        arg0->unk84 = 0;
        return;
    }
    if ((arg0->unkE0 >> 20) & 1) {
        arg0->unkE0 &= 0xFFEFFFFF;
        func_8013E994(arg0);
    }
    func_8013E7D8(arg0);
    func_8013EB8C(arg0);
    switch (arg0->unk80) {
    case 2:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E994(arg0);
        }
        break;
    case 1:
        if (func_8013EBE8(arg0, ptr) == 0) {
            if (arg0->unkC9 != 0) {
                func_8013E934(arg0, ptr);
                cnt = arg0->unkC9 - 1;
                arg0->unkC9 = cnt;
                if (cnt == 0x1B) {
                    arg0->unkC8 = 0xA;
                }
                if (arg0->unkC9 == 0) {
                    ang = ptr->unkAC;
                    rem = (ang + 0x14A) % 0x1000;
                    arg0->unk94 = (s16)((u32)(func_8002FC40(rem) * 5) >> 9);
                    arg0->unk98 = (s16)((u32)(func_8002FB70(rem) * 5) >> 9);
                    arg0->unk96 = -0x38;
                }
            } else {
                func_8013E82C(arg0);
            }
        }
        break;
    }
}
