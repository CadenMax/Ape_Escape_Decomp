#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 padE[2];
} Unk8016F3F4;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0xC];
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 padE[0x10];
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 pad1F[1];
} Unk80170F00;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u8 unk20;
    /* 0x021 */ u8 pad21[5];
    /* 0x026 */ u8 unk26;
    /* 0x027 */ u8 unk27;
    /* 0x028 */ u8 pad28[0xBB];
    /* 0x0E3 */ u8 unkE3;
    /* 0x0E4 */ u8 padE4[6];
    /* 0x0EA */ u16 unkEA;
    /* 0x0EC */ u16 unkEC;
    /* 0x0EE */ u8 padEE[0x12];
    /* 0x100 */ u8 unk100;
    /* 0x101 */ u8 unk101;
    /* 0x102 */ u8 pad102[0x12];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u8 pad118[8];
} Struct8016F3F8;

extern Struct8016F3F8 D_8016F3F8[];
extern u16 D_8016E370[][51];
extern Unk8016F3F4 *D_8016F3F4;
extern Unk80170F00 D_80170F00;

void func_8012612C(void) {
    Unk80170F00 *g;
    Unk8016F3F4 *e;
    Struct8016F3F8 *p;
    u16 i;
    u16 j;

    g = &D_80170F00;
    p = D_8016F3F8;
    for (i = 0; i < 0x18; i++, p++) {
        if (p->unkE3 == 1) {
            if (p->unk26 == p->unkE3) {
                for (j = 0; j < 0x18; j++) {
                    if (D_8016E370[j][3] == i) {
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
                g->unk1E = 0;
            }
        }
    next:
        ;
    }

    for (i = 0; i < 0x18; i++) {
        e = D_8016F3F4 + i;
        if ((e->unkC & 0x7FFF) < 0x10) {
            if (D_8016E370[i][4] == 1) {
                if (D_8016E370[i][0xD] != 0) {
                    g->unkD -= (g->unkD != 0);
                }
                for (j = 0; j < 0x18; j++) {
                    if ((D_8016E370[i][5] < D_8016E370[j][5]) && (D_8016E370[j][5] != 0xFFFF)) {
                        D_8016E370[j][5] = D_8016E370[j][5] - 1;
                    }
                }
                for (j = 0; j < 0x33; j++) {
                    D_8016E370[i][j] = 0;
                }
                D_8016E370[i][3] = 0xFFFF;
                D_8016E370[i][0x13] = 0xFFFF;
                D_8016E370[i][0x12] = 0xFFFF;
                D_8016E370[i][0x11] = 0xFFFF;
                D_8016E370[i][5] = 0xFFFF;
                D_8016E370[i][0x27] = 0x78;
                g->unk0 -= (g->unk0 != 0);
            }
        }
    }
}
