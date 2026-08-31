#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[0x10];
    u16 unk1A;
    u8 pad1C[0x4A];
} UnkStruct8017DB30;

typedef struct {
    s16 pad0[4];
    s16 unk8;
    s16 unkA;
    s16 padC[2];
} UnkStruct8017EBB4Entry;

typedef struct {
    UnkStruct8017EBB4Entry unk0[0x18];
    s16 pad180[6];
    s16 unk18C;
    s16 unk18E;
} UnkStruct8017EBB4;

typedef struct {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
    u8 pad28[0xBB];
    u8 unkE3;
    u8 padE4;
    u8 unkE5;
    u8 padE6[4];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[0x26];
    s32 unk114;
    u8 pad118[8];
} UnkStruct8017EBB8;

extern s32 func_80132B44(s32 arg0);
extern void func_8012EFB0(s32 arg0);
extern UnkStruct8017EBB8 D_8017EBB8[];
extern UnkStruct8017DB30 D_8017DB30[];
extern UnkStruct8017EBB4 *D_8017EBB4;

void func_80134BE0(s32 arg0) {
    u8 i;
    UnkStruct8017EBB8 *p;
    UnkStruct8017DB30 *q;

    p = D_8017EBB8;
    if (func_80132B44(arg0) != 0) {
        return;
    }

    for (i = 0; i < 0x18; i++, p++) {
        q = &D_8017DB30[i];
        if (q->unk1A != 0) {
            q->unk8 = 1;
            if ((s16)arg0 != 0) {
                D_8017EBB4->unk0[i].unk8 = 0;
                D_8017EBB4->unk0[i].unkA = 0;
            }
            if (i < 0x10) {
                D_8017EBB4->unk18C = 1 << i;
            } else {
                D_8017EBB4->unk18E = 1 << (i - 0x10);
            }
            func_8012EFB0(2);
        }
        if (p->unk26 != 0) {
            p->unk114 = 0;
            p->unk26 = 0;
            p->unk27 = 0;
            p->unkEC = 0;
            p->unkEA = 0;
            p->unkE5 = 0;
            p->unkE3 = 0;
        }
    }
}
