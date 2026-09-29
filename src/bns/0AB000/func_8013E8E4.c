#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8  unk6;
    u8  unk7;
    u8  unk8;
    u8  pad[3];
} Effect;

typedef struct {
    u8  pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Source;

extern Effect D_80140D00[];
extern Source D_800EC2A0_player;
extern void Sound_PlaySE_800878D0(s32, s32, Source *, s32);

void func_8013E8E4(void) {
    s32 i = 3;
    Effect *p = D_80140D00;
    s32 flag = 1;
    s32 type = 0x1B;
    Source *src = &D_800EC2A0_player;
    s32 alpha = 0x40;

    do {
        i--;
        if (p->unk6 == 0) {
            p->unk6 = flag;
            p->unk7 = type;
            p->unk0 = src->unk24;
            p->unk2 = src->unk28 - 0x40;
            p->unk4 = src->unk2C;
            p->unk8 = alpha;
            Sound_PlaySE_800878D0(0x18, i, src, flag);
            return;
        }
        p++;
    } while (i >= 0);
}
