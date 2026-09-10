#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} SpuVoiceRegs;

typedef struct {
    SpuVoiceRegs voice[24];
    u16 unk180[4];
    u16 unk188;
    u16 unk18A;
    u16 unk18C;
    u16 unk18E;
    u16 unk190[0xD];
    u16 unk1AA;
    u16 unk1AC;
} SpuRegs;

typedef struct {
    u8 b[0x10];
} Buf16;

typedef struct {
    s16 unk0[0x32];
    s16 unk64;
} Chan;

typedef struct {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[9];
    u8 unkD;
    u8 padE[0xA];
    void *unk18;
    u8 pad1C[0x22];
    s16 unk3E;
} SndCtrl;

extern Buf16 D_80100C54;
extern SpuRegs *D_8016F3F4;
extern volatile u32 *D_8016F3C0;
extern volatile u32 *D_8016F3C4;
extern volatile u32 *D_8016F3C8;
extern volatile u32 *D_8016F3CC;
extern volatile u32 *D_8016F3D0;
extern Chan D_8016E370[];
extern s32 D_8016ED00[0x7F][3];
extern SndCtrl D_80170F00;

extern void func_801274E4(void *, s32, s32);
extern s16 func_801276D8(void);
extern void func_80123490(s32);
extern void func_8011D5A8(void);
extern void func_8012637C(void *);
extern void *func_801292E4(s32, s32, s32, s32);
extern void func_80129304(void *);
extern void func_8011D5B8(void);

void func_80127078(void) {
    SndCtrl *ctrl = &D_80170F00;
    volatile u16 *spu = (volatile u16 *)0x1F801C00;
    Buf16 buf = D_80100C54;
    u16 i;
    u16 j;

    for (i = 0; i < 0x100; i++) {
        spu[i] = 0;
    }

    D_8016F3F4 = (SpuRegs *)0x1F801C00;
    D_8016F3C0 = (volatile u32 *)0x1F8010C0;
    D_8016F3C4 = (volatile u32 *)0x1F8010C4;
    D_8016F3C8 = (volatile u32 *)0x1F8010C8;
    D_8016F3CC = (volatile u32 *)0x1F8010F0;
    D_8016F3D0 = (volatile u32 *)0x1F801014;
    D_8016F3F4->unk1AC = 4;
    func_8011D5A8();
    func_8012637C((void *)((u8 *)&func_8012637C + 0x24));
    ctrl->unk18 = func_801292E4(0xF0000009, 0x20, 0x2000, 0);
    func_80129304(ctrl->unk18);
    func_8011D5B8();
    *D_8016F3CC |= 0xB0000;
    ctrl->unk3 = 8;
    ctrl->unk0 = 0;
    ctrl->unkD = 0;
    ctrl->unk3E = 0x3C;
    D_8016F3F4->unk1AA = 0xC000;
    func_80123490(2);
    func_801274E4(&buf, 0x1010, 0x10);
    while (func_801276D8() != 0) {
    }

    for (i = 0; i < 0x18; i++) {
        D_8016F3F4->voice[i].unk0 = 0;
        D_8016F3F4->voice[i].unk2 = 0;
        D_8016F3F4->voice[i].unk4 = 0x1000;
        D_8016F3F4->voice[i].unk6 = 0x1010;
        D_8016F3F4->voice[i].unk8 = 0;
        D_8016F3F4->voice[i].unkA = 0;
    }

    D_8016F3F4->unk188 = 0xFFFF;
    D_8016F3F4->unk18A = 0xFF;
    func_80123490(4);
    D_8016F3F4->unk18C = 0xFFFF;
    D_8016F3F4->unk18E = 0xFF;

    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x32; j++) {
            D_8016E370[i].unk0[j] = 0;
        }
    }

    for (i = 0; i < 0x7F; i++) {
        for (j = 0; j < 3; j++) {
            D_8016ED00[i][j] = 0;
        }
    }

    for (i = 0; i < 0x18; i++) {
        D_8016E370[i].unk0[0x27] = 0x78;
    }
}
