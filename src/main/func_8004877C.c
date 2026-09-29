#include "ctx.h"

typedef struct Scratch {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x2C - 0x16];
    s32 unk2C;
    u8 pad30[0x40 - 0x30];
    u16 unk40;
    u16 unk42;
    u16 unk44;
} Scratch;

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

typedef struct Struct800E6990 {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x38 - 0x33];
    u8 unk38;
} Struct800E6990;

typedef struct Struct800E53E0 {
    u8 pad0[0x158];
    s32 unk158;
    u8 pad15C[4];
    s32 unk160;
} Struct800E53E0;

extern u8 D_800E69C8;
extern s32 D_800B4E04;
extern Struct800E6990 D_800E6990_cameraCtl;
extern Struct800E53E0 D_800E53E0;

extern void Sound_PlaySE_800878D0(s32);
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern void func_80049614(Actor *, s32);
extern void func_80048768(void);
extern void func_80048450(void);
extern s32 Radar_CloseUpAvailable_8004690C(void);
extern s32 func_8009A25C(s32);
extern void func_80047EAC(void);
extern void func_8004B530(void);
extern void func_80046998(s32, s32, s32);
extern void func_80047F00(void);
extern void func_80048D30(Actor *, u16 *, s32);
extern void func_80046990(void);
extern void func_80060468(s32);

void func_8004877C(Actor *arg0) {
    Scratch *sp = (Scratch *)0x1F800000;

    if (D_800E69C8 == 1) {
        if ((Radar_CloseUpAvailable_8004690C() == 0) || (func_8009A25C(D_800B4E04) == 0)) {
            func_80048768();
            return;
        }
    }

    if (((D_800E53E0.unk160 & D_800E53E0.unk158) & 1) && (Radar_CloseUpAvailable_8004690C() != 0)) {
        func_80048450();
        switch (D_800E6990_cameraCtl.unk38) {
        case 0:
            func_80047EAC();
            if (D_800B4E04 != 0) {
                D_800E6990_cameraCtl.unk38 = 1;
                func_8004B530();
                D_800E6990_cameraCtl.unk32 = 0;
                func_80046998(3, 0xC8, -0x3C);
                Sound_PlaySE_800878D0(4);
                func_80047F00();
                func_80048D30(arg0, &sp->unk10, 0x333);
                arg0->unk40 = Math_AngleXZ_80046360(-(s16)sp->unk40, -(s16)sp->unk44);
                arg0->unk33 = 1;
                arg0->unk38 = 0x460;
                arg0->unk4 = 0x460;
                arg0->unk32 = 0;
            }
            break;
        case 1:
            func_80048768();
            func_80046998(3, 0xC8, -0x3C);
            Sound_PlaySE_800878D0(5);
            break;
        case 2:
            func_80046990();
            break;
        }
    }

    if (D_800E69C8 == 1) {
        func_80047F00();
        sp->unk2C = func_80043420((s16)sp->unk10, (s16)sp->unk12, (s16)sp->unk14);
        func_80049614(arg0, 1);
        func_80060468(D_800B4E04);
    }
}
