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

extern Buf16 D_800A6B80;
extern SpuRegs *D_800E1934;
extern volatile u32 *D_800E1900;
extern volatile u32 *D_800E1904;
extern volatile u32 *D_800E1908;
extern volatile u32 *D_800E190C;
extern volatile u32 *D_800E1910;
extern Chan D_800E08B0[];
extern s32 D_800E1240[0x7F][3];
extern SndCtrl D_800F7680;

extern void func_800A1910(void *, s32, s32);
extern s16 func_800A1B04(void);
extern void func_8009D87C(s32);
extern void func_8002F230(void);
extern void func_800A07BC(void *);
extern void *func_8002F5D0(s32, s32, s32, s32);
extern void func_8002F5E0(void *);
extern void func_8002F250(void);

void func_800A14CC(void) {
    SndCtrl *ctrl = &D_800F7680;
    volatile u16 *spu = (volatile u16 *)0x1F801C00;
    Buf16 buf = D_800A6B80;
    u16 i;
    u16 j;

    for (i = 0; i < 0x100; i++) {
        spu[i] = 0;
    }

    D_800E1934 = (SpuRegs *)0x1F801C00;
    D_800E1900 = (volatile u32 *)0x1F8010C0;
    D_800E1904 = (volatile u32 *)0x1F8010C4;
    D_800E1908 = (volatile u32 *)0x1F8010C8;
    D_800E190C = (volatile u32 *)0x1F8010F0;
    D_800E1910 = (volatile u32 *)0x1F801014;
    D_800E1934->unk1AC = 4;
    func_8002F230();
    func_800A07BC((void *)((u8 *)&func_800A07BC + 0x24));
    ctrl->unk18 = func_8002F5D0(0xF0000009, 0x20, 0x2000, 0);
    func_8002F5E0(ctrl->unk18);
    func_8002F250();
    *D_800E190C |= 0xB0000;
    ctrl->unk3 = 8;
    ctrl->unk0 = 0;
    ctrl->unkD = 0;
    ctrl->unk3E = 0x3C;
    D_800E1934->unk1AA = 0xC000;
    func_8009D87C(2);
    func_800A1910(&buf, 0x1010, 0x10);
    while (func_800A1B04() != 0) {
    }

    for (i = 0; i < 0x18; i++) {
        D_800E1934->voice[i].unk0 = 0;
        D_800E1934->voice[i].unk2 = 0;
        D_800E1934->voice[i].unk4 = 0x1000;
        D_800E1934->voice[i].unk6 = 0x1010;
        D_800E1934->voice[i].unk8 = 0;
        D_800E1934->voice[i].unkA = 0;
    }

    D_800E1934->unk188 = 0xFFFF;
    D_800E1934->unk18A = 0xFF;
    func_8009D87C(4);
    D_800E1934->unk18C = 0xFFFF;
    D_800E1934->unk18E = 0xFF;

    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x32; j++) {
            D_800E08B0[i].unk0[j] = 0;
        }
    }

    for (i = 0; i < 0x7F; i++) {
        for (j = 0; j < 3; j++) {
            D_800E1240[i][j] = 0;
        }
    }

    for (i = 0; i < 0x18; i++) {
        D_800E08B0[i].unk0[0x27] = 0x78;
    }
}
