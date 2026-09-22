#include "ctx.h"

typedef struct Chan {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[9];
    s32 unkC;
    u8 pad10[0x15];
    u8 unk25;
    u8 pad26;
    u8 unk27;
    s32 unk28;
    u8 pad2C[7];
    u8 unk33;
    u8 pad34;
    u8 unk35;
    u8 pad36[0xDA - 0x36];
    u16 unkDA;
    u16 unkDC;
    u16 unkDE;
    u16 unkE0;
    u8 unkE2;
    u8 padE3[0x104 - 0xE3];
    u16 unk104;
    u8 pad106[0x114 - 0x106];
    s32 unk114;
    u8 pad118[8];
} Chan;

typedef struct SndCtrl {
    u8 pad0;
    u8 unk1;
    u8 pad2[2];
    u8 unk4;
    u8 pad5[0xB];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[0x32 - 0x18];
    u16 unk32;
    u8 pad34[2];
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
} SndCtrl;

typedef struct SpuRegs {
    u8 pad0[0x188];
    u16 unk188;
    u16 unk18A;
    u16 unk18C;
    u16 unk18E;
    u8 pad190[4];
    u16 unk194;
    u16 unk196;
    u16 unk198;
    u16 unk19A;
} SpuRegs;

typedef struct Prog {
    u8 pad0[4];
    u8 unk4;
} Prog;

extern Chan D_800F5B80[];
extern SndCtrl D_800F7680;
extern SpuRegs *D_800E1934;
extern u8 *D_800E1914;
extern Prog *D_800B4EA0;

extern void func_800A1458(s32);
extern void func_800A056C(void);
extern void func_8009D8A8(u8);
extern void func_800A049C(u8);
extern u8 func_8009D950(u8);
extern void func_8009ED28(u8);
extern void func_8009EF08(u8);
extern void func_8009FBE8(u8);
extern void func_8009F2F8(u8);
extern void func_8009F648(u8);
extern void func_8009F988(u8);
extern void func_8009F140(u8);
extern void func_8009FB08(u8);
extern void func_800A029C(u8);
extern void func_8009FF94(u8);
extern void func_800A0018(u8);
extern void func_800A0130(u8);
extern void func_8009E3BC(u8);
extern void func_8009C0DC(u8);
extern void func_8009C85C(u8);
extern void func_8009ECB0(u8);
extern void func_8009EB8C(u8);
extern void func_8009EC64(u8);
extern void func_800A0C44(u8);
extern void func_8009D87C(s32);
extern void func_8009CEF8(void);
extern void func_800A0F64(void);

void func_8009BB70(void) {
    Chan *p;
    SndCtrl *c;

    p = D_800F5B80;
    c = &D_800F7680;
    func_800A1458(1);
    func_800A056C();
    for (c->unk1 = 0; c->unk1 < 0x18; c->unk1++, p++) {
        if (p->unk25 == 1 || p->unk27 == 1) {
            func_8009D8A8(c->unk1);
            while (p->unk114 == 0) {
                func_800A049C(c->unk1);
                if (func_8009D950(c->unk1) == 0) {
                    p->unkC += 3;
                    c->unk4 = 0;
                } else {
                    c->unk4 = 1;
                    switch (p->unk0 & 0xF0) {
                    case 0xF0:
                        switch (p->unk2) {
                        case 0x2F:
                            func_8009EB8C(c->unk1);
                            goto out;
                        case 0x51:
                            func_8009EC64(c->unk1);
                            break;
                        }
                        break;
                    case 0xC0:
                        func_8009ECB0(c->unk1);
                        break;
                    case 0xB0:
                        switch (p->unk2) {
                        case 1:
                            func_8009ED28(c->unk1);
                            break;
                        case 2:
                            func_8009EF08(c->unk1);
                            break;
                        case 6:
                            func_8009FBE8(c->unk1);
                            break;
                        case 7:
                            func_8009F2F8(c->unk1);
                            break;
                        case 10:
                            if (c->unk32 != 0) {
                                if (p->unk25 != 0) {
                                    D_800B4EA0->unk4 = D_800E1914[p->unkC + 2];
                                    p->unkC += 3;
                                } else {
                                    p->unkC += 6;
                                }
                            } else {
                                func_8009F648(c->unk1);
                            }
                            break;
                        case 64:
                            func_8009F988(c->unk1);
                            break;
                        case 65:
                            func_8009F140(c->unk1);
                            break;
                        case 96:
                            func_8009FB08(c->unk1);
                            func_800A029C(c->unk1);
                            goto out;
                        case 98:
                            func_8009FF94(c->unk1);
                            break;
                        case 99:
                            func_800A0018(c->unk1);
                            break;
                        }
                        break;
                    case 0xE0:
                        func_800A0130(c->unk1);
                        break;
                    case 0x80:
                        func_8009E3BC(c->unk1);
                        break;
                    case 0xA0:
                        func_8009C0DC(c->unk1);
                        break;
                    case 0x90:
                        func_8009C85C(c->unk1);
                        break;
                    }
                }
                func_800A029C(c->unk1);
            }
        out:
            if (c->unk4 != 0) {
                c->unk36 |= p->unkDA;
                c->unk38 |= p->unkDC;
                c->unk3A |= p->unkDE;
                c->unk3C |= p->unkE0;
                p->unkDC = 0;
                p->unkDA = 0;
                p->unkE0 = 0;
                p->unkDE = 0;
                c->unk4 = 0;
            }
            if ((p->unk104 != 0 || p->unk27 == 1) && p->unk114 != 0) {
                p->unk114--;
            }
            if (p->unk33 != 0) {
                p->unk0 = p->unk35;
                p->unk1 = p->unk35;
                p->unkC = p->unk28;
                p->unk33 = 0;
                if (p->unkE2 != 0) {
                    p->unk27 = 1;
                    p->unkE2 = 0;
                } else {
                    p->unk25 = 1;
                    p->unk114 = 0;
                }
            }
        }
        func_800A0C44(c->unk1);
    }
    D_800E1934->unk194 = c->unk14;
    D_800E1934->unk196 = c->unk16;
    D_800E1934->unk198 = c->unk10;
    D_800E1934->unk19A = c->unk12;
    if (c->unk3A + c->unk3C != 0) {
        D_800E1934->unk18C = c->unk3A;
        D_800E1934->unk18E = c->unk3C;
        func_8009D87C(2);
    }
    if (c->unk36 + c->unk38 != 0) {
        D_800E1934->unk188 = c->unk36;
        D_800E1934->unk18A = c->unk38;
    }
    c->unk38 = 0;
    c->unk36 = 0;
    c->unk3C = 0;
    c->unk3A = 0;
    func_8009CEF8();
    func_800A0F64();
    func_800A1458(0);
}
