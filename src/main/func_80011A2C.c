#include "ctx.h"

typedef struct {
    u8 pad0[0x20];
    void *unk20;
    s32 unk24;
    u8 pad1[0x18];
} Struct11A2C;

typedef struct {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad1[0x16];
    u8 unk8140;
    u8 pad2[1];
    u16 unk8142;
} StructEC410;

extern StructEC410 D_800EC410;
extern s8 D_800A85E8[];

extern u16 *func_800119F4(s32);
extern void func_800865B4(void);
extern void func_80011C1C(s32, Struct11A2C *);
extern void func_8005CEE0(void);
extern void func_8002F230(void);
extern void func_8002F920(Struct11A2C *, s32, s32);
extern void func_80028370(s32);
extern void func_800284E4(s32);
extern void func_8005CD70(void);
extern void func_800865D4(void);
extern void func_80011754(void);

s32 func_80011A2C(s32 arg0) {
    Struct11A2C sp10;
    u16 *buf;
    u16 *src;
    s16 i;

    src = func_800119F4(arg0);
    buf = (u16 *)0x1F800000;
    buf[0] = 0;
    if (D_800EC410.unk8142 != 0) {
        buf[0] = 1;
    }
    if (D_800EC410.unk8140 != 0) {
        buf[0] |= 2;
    }
    for (i = 0; i < 0x40; i++) {
        buf[i + 1] = src[i];
    }
    func_800865B4();
    func_80011C1C(D_800A85E8[arg0], &sp10);
    func_8005CEE0();
    sp10.unk20 = (void *)0x801EFFF0;
    sp10.unk24 = 0;
    func_8002F230();
    func_8002F920(&sp10, 1, 0);
    func_80028370(0);
    func_800284E4(0);
    func_8005CD70();
    if (buf[0] & 1) {
        D_800EC410.unk8142 = 1;
    } else {
        D_800EC410.unk8142 = 0;
    }
    if (buf[0] & 2) {
        D_800EC410.unk8140 = 1;
    } else {
        D_800EC410.unk8140 = 0;
    }
    src = func_800119F4(arg0);
    for (i = 0; i < 0x40; i++) {
        src[i] = buf[i + 1];
    }
    func_800865D4();
    func_80011754();
    D_800EC410.unk8128 = 3;
    return 0;
}
