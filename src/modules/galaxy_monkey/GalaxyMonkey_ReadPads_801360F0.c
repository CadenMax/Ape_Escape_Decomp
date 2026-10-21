#include "ctx.h"
#include "galaxymonkey.h"

typedef struct PadBuf {
    u8 status; // 0x00
    u8 type; // 0x01
    u8 btn0; // 0x02
    u8 btn1; // 0x03
    u8 rx;                              // right stick x (PadRecv.rx)
    u8 ry;                              // right stick y (PadRecv.ry)
    u8 anaX; // 0x06
    u8 anaY; // 0x07
    u8 unk08[0x1A]; // 0x08
} PadBuf; // size = 0x22

extern GalaxyPlayers D_8013FC38_players;
extern GalaxyPlayer D_8013FC48_playersPl[2];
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
        D_8013FC38_players.pl[i].recv = (PadRecv *)&D_800E5390_padBufs[i];

        if (D_800E5390_padBufs[i].type != 0x73) {
            D_800E5390_padBufs[i].status = 0xFF;
            D_800E5390_padBufs[i].btn0 = 0xFF;
            D_800E5390_padBufs[i].btn1 = 0xFF;
        }
    }

    p0 = (PadBuf *)D_8013FC48_playersPl[0].recv;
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

    old0 = D_8013FC38_players.held1;
    D_8013FC38_players.held1 = val0;
    D_8013FC38_players.changed1 = old0 ^ val0;

    p1 = (PadBuf *)D_8013FC38_players.pl[1].recv;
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

    old1 = D_8013FC38_players.held2;
    D_8013FC38_players.held2 = val1;
    D_8013FC38_players.changed2 = old1 ^ val1;

    GalaxyMonkey_UpdateVibration_8013E908();
}
