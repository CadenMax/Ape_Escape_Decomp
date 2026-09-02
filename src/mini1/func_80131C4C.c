#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 pad1[0xC];
    u8 unkD;
    u8 padE[0x10];
    u8 unk1E;
    u8 pad1F[0x21];
} Struct801806C0;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[5];
    u8 unk26;
    u8 unk27;
    u8 pad28[0xE3 - 0x28];
    u8 unkE3;
    u8 padE4[0xEA - 0xE4];
    u16 unkEA;
    u16 unkEC;
    u8 padEE[0x100 - 0xEE];
    u8 unk100;
    u8 unk101;
    u8 pad102[0x114 - 0x102];
    s32 unk114;
    u8 pad118[8];
} Struct8017EBB8;

typedef struct {
    u16 v[8];
} SpuVoice;

typedef struct {
    SpuVoice voice[24];
} SpuRegs;

extern Struct801806C0 D_801806C0;
extern Struct8017EBB8 D_8017EBB8[];
extern u16 D_8017DB30[24][0x33];
extern SpuRegs *D_8017EBB4;

void func_80131C4C(void) {
    Struct801806C0 *ctl;
    Struct8017EBB8 *p;
    u16 i;
    u16 j;
    u8 tmp;
    u16 val;

    ctl = &D_801806C0;
    p = D_8017EBB8;
    for (i = 0; i < 24; i++) {
        tmp = p->unkE3;
        if (tmp == 1 && p->unk26 == tmp) {
            for (j = 0; j < 24; j++) {
                if (D_8017DB30[j][3] == i) {
                    goto next;
                }
            }
            p->unk114 = 0;
            p->unk26 = 0;
            p->unk27 = 0;
            p->unkE3 = 0;
            p->unkEC = 0;
            p->unkEA = 0;
            p->unk100 = 0;
            p->unk101 = 0;
            p->unk20 = 0;
            ctl->unk1E = 0;
        }
    next:
        p++;
    }

    for (i = 0; i < 24; i++) {
        if ((D_8017EBB4->voice[i].v[6] & 0x7FFF) < 0x10 && D_8017DB30[i][4] == 1) {
            if (D_8017DB30[i][13] != 0) {
                ctl->unkD -= (ctl->unkD != 0);
            }
            for (j = 0; j < 24; j++) {
                val = D_8017DB30[j][5];
                if (D_8017DB30[i][5] < val && val != 0xFFFF) {
                    D_8017DB30[j][5] = val - 1;
                }
            }
            for (j = 0; j < 0x33; j++) {
                D_8017DB30[i][j] = 0;
            }
            D_8017DB30[i][3] = 0xFFFF;
            D_8017DB30[i][19] = 0xFFFF;
            D_8017DB30[i][18] = 0xFFFF;
            D_8017DB30[i][17] = 0xFFFF;
            D_8017DB30[i][5] = 0xFFFF;
            D_8017DB30[i][39] = 0x78;
            ctl->unk0 -= (ctl->unk0 != 0);
        }
    }
}
