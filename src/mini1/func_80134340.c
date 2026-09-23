#include "ctx.h"

typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 padA[6];
} Trk;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Hd;

typedef struct {
    s32 unk0;
    Hd *unk4;
    s32 unk8;
} SeqTab;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    Trk *unk10;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 unk25;
    u8 pad26[0x31 - 0x26];
    u8 unk31;
    u8 pad32[0xDE - 0x32];
    u16 unkDE;
    u16 unkE0;
    u8 padE2[2];
    u8 unkE4;
    u8 padE5[0x120 - 0xE5];
} Seq;

typedef struct {
    s16 unk0;
    u8 pad2[4];
    u16 unk6;
    s16 unk8;
    u8 padA[0x14 - 0xA];
    s16 unk14;
    s16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u8 pad1C[0x38 - 0x1C];
    s16 unk38;
    u8 pad3A[0x66 - 0x3A];
} Voice;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 padC[4];
} Vattr;

typedef struct {
    u8 pad0[0x18C];
    u16 unk18C;
    u16 unk18E;
} Spu;

extern Seq D_8017EBB8[];
extern SeqTab D_8017E4C0[];
extern Hd *D_8017EBB0;
extern Voice D_8017DB30[];
extern Vattr *D_8017EBB4;
extern Trk *D_8018070C;
extern void func_8012FCAC(s32, s32);
extern void func_8012EFB0(s32);

void func_80134340(s16 arg0, s16 mode) {
    Seq *p;
    u8 flag;
    u8 i;
    Voice *v;

    flag = 0;
    p = D_8017EBB8;
    p = &p[arg0];
    D_8017EBB0 = D_8017E4C0[p->unk20].unk4;
    if (p->unk24 != 1 || D_8017EBB0->unk10 == -1 || D_8017E4C0[p->unk20].unk0 != 1) {
        return;
    }
    switch (mode) {
    case 1:
        flag = 1;
        p->unkC = 0x110;
        p->unk25 = 0;
        p->unk18 = 1;
        p->unkE4 = 0;
        p->unk31 = 0;
        break;
    case 0:
        p->unkC = 0x110;
        p->unk25 = 0;
        p->unk18 = 1;
        p->unkE4 = 0;
        p->unk31 = 0;
        break;
    case 2:
        if (p->unk25) {
            p->unk25 = 0;
            p->unkE4 = 1;
        } else {
            if (p->unk18 == 1) {
                break;
            }
            p->unk25 = 1;
            p->unkE4 = 0;
            return;
        }
        break;
    case 3:
        if (!p->unk25) {
            if (p->unk18 != 1) {
                p->unk25 = 1;
                p->unkE4 = 0;
            }
        } else {
            p->unk25 = 0;
            p->unkE4 = 1;
        }
        return;
    default:
        return;
    }
    for (i = 0; i < 24; i++) {
        v = &D_8017DB30[i];
        if (v->unk6 == arg0 && v->unk1A == 0) {
            v->unk8 = 1;
            v->unk0 = 0;
            v->unk38 = 0x40;
            v->unk14 = 0;
            v->unk16 = 0;
            func_8012FCAC((u8)arg0, i);
            if (flag) {
                { Vattr *a = &D_8017EBB4[i]; a->unk8 = 0; a->unkA = 0; }
            }
        }
    }
    D_8018070C = p->unk10 + 1;
    for (i = 0; i < 16; i++) {
        D_8018070C->unk9 = 0;
        D_8018070C++;
    }
    ((Spu *)D_8017EBB4)->unk18C = p->unkDE;
    func_8012EFB0(2);
    ((Spu *)D_8017EBB4)->unk18E = p->unkE0;
    p->unkE0 = 0;
    p->unkDE = 0;
}
