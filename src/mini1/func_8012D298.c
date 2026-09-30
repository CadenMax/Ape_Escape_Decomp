#include "ctx.h"
#include "sound.h"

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

extern SndSeq D_8017EBB8[];
extern SndCtl D_801806C0;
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
    SndSeq *p;
    SndCtl *c;

    p = D_8017EBB8;
    c = &D_801806C0;
    func_80132B24(1);
    func_80131C4C();
    for (c->curSeq = 0; c->curSeq < 0x18; c->curSeq++, p++) {
        if (p->playing == 1 || p->sePlaying == 1) {
            func_8012EFDC(c->curSeq);
            while (p->wait == 0) {
                func_80131B7C(c->curSeq);
                if (func_8012F084(c->curSeq) == 0) {
                    p->pos += 3;
                    c->eventOk = 0;
                } else {
                    c->eventOk = 1;
                    switch (p->status & 0xF0) {
                    case 0xF0:
                        switch (p->data1) {
                        case 0x2F:
                            func_80130280(c->curSeq);
                            goto out;
                        case 0x51:
                            func_80130358(c->curSeq);
                            break;
                        }
                        break;
                    case 0xC0:
                        func_801303A4(c->curSeq);
                        break;
                    case 0xB0:
                        switch (p->data1) {
                        case 1:
                            func_8013041C(c->curSeq);
                            break;
                        case 2:
                            func_801305FC(c->curSeq);
                            break;
                        case 6:
                            func_801312B8(c->curSeq);
                            break;
                        case 7:
                            func_801309E8(c->curSeq);
                            break;
                        case 10:
                            if (c->mono != 0) {
                                if (p->playing != 0) {
                                    D_8018070C->unk4 = D_8017EB94[p->pos + 2];
                                    p->pos += 3;
                                } else {
                                    p->pos += 6;
                                }
                            } else {
                                func_80130D34(c->curSeq);
                            }
                            break;
                        case 64:
                            func_80131064(c->curSeq);
                            break;
                        case 65:
                            func_80130834(c->curSeq);
                            break;
                        case 96:
                            func_801311D8(c->curSeq);
                            func_80131974(c->curSeq);
                            goto out;
                        case 98:
                            func_8013166C(c->curSeq);
                            break;
                        case 99:
                            func_801316F0(c->curSeq);
                            break;
                        }
                        break;
                    case 0xE0:
                        func_80131808(c->curSeq);
                        break;
                    case 0x80:
                        func_8012FAB0(c->curSeq);
                        break;
                    case 0xA0:
                        func_8012D804(c->curSeq);
                        break;
                    case 0x90:
                        func_8012DF84(c->curSeq);
                        break;
                    }
                }
                func_80131974(c->curSeq);
            }
        out:
            if (c->eventOk != 0) {
                c->keyOnLo |= p->keyOnLo;
                c->keyOnHi |= p->keyOnHi;
                c->keyOffLo |= p->keyOffLo;
                c->keyOffHi |= p->keyOffHi;
                p->keyOnHi = 0;
                p->keyOnLo = 0;
                p->keyOffHi = 0;
                p->keyOffLo = 0;
                c->eventOk = 0;
            }
            if ((p->tempo != 0 || p->sePlaying == 1) && p->wait != 0) {
                p->wait--;
            }
            if (p->loopJump != 0) {
                p->status = p->loopStatus;
                p->runStatus = p->loopStatus;
                p->pos = p->loopPos;
                p->loopJump = 0;
                if (p->seLoop != 0) {
                    p->sePlaying = 1;
                    p->seLoop = 0;
                } else {
                    p->playing = 1;
                    p->wait = 0;
                }
            }
        }
        func_80132328(c->curSeq);
    }
    D_8017EBB4->unk194 = c->noiseOnLo;
    D_8017EBB4->unk196 = c->noiseOnHi;
    D_8017EBB4->unk198 = c->reverbOnLo;
    D_8017EBB4->unk19A = c->reverbOnHi;
    if (c->keyOffLo + c->keyOffHi != 0) {
        D_8017EBB4->unk18C = c->keyOffLo;
        D_8017EBB4->unk18E = c->keyOffHi;
        func_8012EFB0(2);
    }
    if (c->keyOnLo + c->keyOnHi != 0) {
        D_8017EBB4->unk188 = c->keyOnLo;
        D_8017EBB4->unk18A = c->keyOnHi;
    }
    c->keyOnHi = 0;
    c->keyOnLo = 0;
    c->keyOffHi = 0;
    c->keyOffLo = 0;
    func_8012E654();
    func_80132648();
    func_80132B24(0);
}

