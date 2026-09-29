#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Struct7860;

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E;
    u8 pad7F[0x1B];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    u8 padA8[0xE4 - 0xA8];
} Struct6A20;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} StructEC2A0;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
} StructEC410;

extern Struct7860 D_800E7860;
extern Struct6A20 D_800E6A20_zako[];
extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_80056BE4(s32 arg0, s32 arg1, s32 arg2);

void func_80057A48(void) {
    Struct6A20 *p;
    s32 angle;

    if (D_800E7860.unk6 != 0) {
        D_800E7860.unk6--;
    }
    if (D_800E7860.unk1 < 3 && D_800E7860.unk6 == 0) {
        p = &D_800E6A20_zako[D_800E7860.unk2];
        angle = func_80046638(D_800EC2A0_player.unk24 - p->unk9A, 0, D_800EC2A0_player.unk2C - p->unk9E);
        if (p->unk7E == 0x2E && func_80056BE4(p->unk7E, 0, D_800E7860.unk2) != 0) {
            D_800AE9D2 = D_800AE9D2 * 5 + 1;
            D_800E7860.unk6 = (((D_800AE9D2 >> 8) * 15) >> 7) + 0x1E;
            D_800E7860.unk1++;
        } else if (angle < p->unkA4 && p->unkA6 < angle &&
                   func_80056BE4(p->unk7E, 0, D_800E7860.unk2) != 0) {
            if (D_800EC410.unk812E == 0x2C) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                D_800E7860.unk6 = (D_800AE9D0 >> 8) + 0xF0;
            } else {
                D_800E7860.unk6 = 0;
            }
            D_800E7860.unk1++;
        }
    }
}
