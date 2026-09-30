#include "ctx.h"

typedef struct PadBuf {
    /* 0x00 */ u8 status;
    /* 0x01 */ u8 type;
    /* 0x02 */ u8 btn0;
    /* 0x03 */ u8 btn1;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 anaX;
    /* 0x07 */ u8 anaY;
    /* 0x08 */ u8 unk08[0x1A];
} PadBuf; /* size = 0x22 */

typedef struct Ctrl {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ PadBuf *buf;
    /* 0x14 */ s32 unk14[9];
} Ctrl; /* size = 0x38 */

extern Ctrl D_8013FC38_players[2];
extern PadBuf *D_8013FC48;
extern PadBuf D_800E5390_padBufs[2];

extern void GalaxyMonkey_UpdateVibration_8013E908(void);

void GalaxyMonkey_ReadPads_801360F0(void) {
    PadBuf *p0;
    PadBuf *p1;
    s32 i;
    s32 val0;
    s32 val1;
    s32 old0;
    s32 old1;
    s32 t0;
    s32 t1;

    for (i = 0; i < 2; i++) {
        D_8013FC38_players[i].buf = &D_800E5390_padBufs[i];
        if (D_800E5390_padBufs[i].type != 0x73) {
            D_800E5390_padBufs[i].status = 0xFF;
            D_800E5390_padBufs[i].btn0 = 0xFF;
            D_800E5390_padBufs[i].btn1 = 0xFF;
        }
    }

    p0 = D_8013FC48;
    val0 = ~((p0->btn0 << 8) | p0->btn1);
    if (p0->status != 0xFF) {
        t0 = p0->anaX - 0x80;
        if (t0 >= 0x79) {
            val0 |= 0x2000;
        } else if (t0 < -0x78) {
            val0 |= 0x8000;
        }
        t0 = p0->anaY - 0x80;
        if (t0 >= 0x79) {
            val0 |= 0x4000;
        } else if (t0 < -0x78) {
            val0 |= 0x1000;
        }
    }
    old0 = D_8013FC38_players[0].unk00;
    D_8013FC38_players[0].unk00 = val0;
    D_8013FC38_players[0].unk04 = old0 ^ val0;

    p1 = D_8013FC38_players[1].buf;
    val1 = ~((p1->btn0 << 8) | p1->btn1);
    if (p1->status != 0xFF) {
        t1 = p1->anaX - 0x80;
        if (t1 >= 0x79) {
            val1 |= 0x2000;
        } else if (t1 < -0x78) {
            val1 |= 0x8000;
        }
        t1 = p1->anaY - 0x80;
        if (t1 >= 0x79) {
            val1 |= 0x4000;
        } else if (t1 < -0x78) {
            val1 |= 0x1000;
        }
    }
    old1 = D_8013FC38_players[0].unk08;
    D_8013FC38_players[0].unk08 = val1;
    D_8013FC38_players[0].unk0C = old1 ^ val1;

    GalaxyMonkey_UpdateVibration_8013E908();
}
