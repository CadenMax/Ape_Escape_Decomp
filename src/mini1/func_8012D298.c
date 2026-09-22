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

extern Chan D_8017EBB8[];
extern SndCtrl D_801806C0;
extern SpuRegs *D_8017EBB4;
extern u8 *D_8017EB94;
extern Prog *D_8018070C;

extern void func_80132B24(s32);
extern void func_80131C4C(void);
extern void func_8012EFDC(u8);
extern void func_80131B7C(u8);
extern u8 func_8012F084(u8);
extern void func_8013041C(u8);
extern void func_801305FC(u8);
extern void func_801312B8(u8);
extern void func_801309E8(u8);
extern void func_80130D34(u8);
extern void func_80131064(u8);
extern void func_80130834(u8);
extern void func_801311D8(u8);
extern void func_80131974(u8);
extern void func_8013166C(u8);
extern void func_801316F0(u8);
extern void func_80131808(u8);
extern void func_8012FAB0(u8);
extern void func_8012D804(u8);
extern void func_8012DF84(u8);
extern void func_801303A4(u8);
extern void func_80130280(u8);
extern void func_80130358(u8);
extern void func_80132328(u8);
extern void func_8012EFB0(s32);
extern void func_8012E654(void);
extern void func_80132648(void);

void func_8012D298(void) {
    Chan *p;
    SndCtrl *c;

    p = D_8017EBB8;
    c = &D_801806C0;
    func_80132B24(1);
    func_80131C4C();
    for (c->unk1 = 0; c->unk1 < 0x18; c->unk1++, p++) {
        if (p->unk25 == 1 || p->unk27 == 1) {
            func_8012EFDC(c->unk1);
            while (p->unk114 == 0) {
                func_80131B7C(c->unk1);
                if (func_8012F084(c->unk1) == 0) {
                    p->unkC += 3;
                    c->unk4 = 0;
                } else {
                    c->unk4 = 1;
                    switch (p->unk0 & 0xF0) {
                    case 0xF0:
                        switch (p->unk2) {
                        case 0x2F:
                            func_80130280(c->unk1);
                            goto out;
                        case 0x51:
                            func_80130358(c->unk1);
                            break;
                        }
                        break;
                    case 0xC0:
                        func_801303A4(c->unk1);
                        break;
                    case 0xB0:
                        switch (p->unk2) {
                        case 1:
                            func_8013041C(c->unk1);
                            break;
                        case 2:
                            func_801305FC(c->unk1);
                            break;
                        case 6:
                            func_801312B8(c->unk1);
                            break;
                        case 7:
                            func_801309E8(c->unk1);
                            break;
                        case 10:
                            if (c->unk32 != 0) {
                                if (p->unk25 != 0) {
                                    D_8018070C->unk4 = D_8017EB94[p->unkC + 2];
                                    p->unkC += 3;
                                } else {
                                    p->unkC += 6;
                                }
                            } else {
                                func_80130D34(c->unk1);
                            }
                            break;
                        case 64:
                            func_80131064(c->unk1);
                            break;
                        case 65:
                            func_80130834(c->unk1);
                            break;
                        case 96:
                            func_801311D8(c->unk1);
                            func_80131974(c->unk1);
                            goto out;
                        case 98:
                            func_8013166C(c->unk1);
                            break;
                        case 99:
                            func_801316F0(c->unk1);
                            break;
                        }
                        break;
                    case 0xE0:
                        func_80131808(c->unk1);
                        break;
                    case 0x80:
                        func_8012FAB0(c->unk1);
                        break;
                    case 0xA0:
                        func_8012D804(c->unk1);
                        break;
                    case 0x90:
                        func_8012DF84(c->unk1);
                        break;
                    }
                }
                func_80131974(c->unk1);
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
        func_80132328(c->unk1);
    }
    D_8017EBB4->unk194 = c->unk14;
    D_8017EBB4->unk196 = c->unk16;
    D_8017EBB4->unk198 = c->unk10;
    D_8017EBB4->unk19A = c->unk12;
    if (c->unk3A + c->unk3C != 0) {
        D_8017EBB4->unk18C = c->unk3A;
        D_8017EBB4->unk18E = c->unk3C;
        func_8012EFB0(2);
    }
    if (c->unk36 + c->unk38 != 0) {
        D_8017EBB4->unk188 = c->unk36;
        D_8017EBB4->unk18A = c->unk38;
    }
    c->unk38 = 0;
    c->unk36 = 0;
    c->unk3C = 0;
    c->unk3A = 0;
    func_8012E654();
    func_80132648();
    func_80132B24(0);
}

