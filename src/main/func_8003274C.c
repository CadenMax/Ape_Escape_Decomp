#include "ctx.h"
#include "player.h"

typedef struct { u8 unk0[0x10]; } Struct16;

typedef struct {
    u8 *unk0;
    u8 *unk4;
    u8 *unk8;
    u8 *unkC;
} Struct4Ptr;

typedef struct {
    u8 pad0[0x81A4];
    u8 *unk81A4;
    u8 *unk81A8;
    u8 pad81AC[0x58];
    u16 *unk8204;
    s32 *unk8208;
    s32 *unk820C;
    u8 pad8210[0x34];
    u16 unk8244;
    u16 unk8246;
} StructEC410;

extern Player D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern s32 D_800EC0D0_kakeruParams[18];
extern Struct16 D_800EC120[];
extern Struct16 D_800F4CF0[];
extern Struct16 D_800F46F0[];
extern Struct4Ptr D_800F4EA0[];
extern s16 D_800F4E84;

extern void func_80032AFC(s32);
extern void func_80015B50(Player *, void *);
extern void func_80015D30(void *, void *);
extern void func_80099090(void *);

s32 func_8003274C(void) {
    u16 *hdr;
    s32 i;
    s32 n;
    u16 *tbl;

    hdr = (u16 *)0x80103000;
    i = 0;

    D_800EC410.unk81A4 = (u8 *)hdr + hdr[2] * 4;
    D_800EC410.unk8204 = (u16 *)((u8 *)hdr + hdr[4] * 4);
    D_800EC410.unk8208 = (s32 *)((u8 *)hdr + hdr[6] * 4);
    D_800EC410.unk820C = (s32 *)((u8 *)hdr + hdr[8] * 4);
    D_800EC410.unk81A8 = (u8 *)hdr + hdr[10] * 4;

    do {
        D_800F4EA0[i].unk0 = (u8 *)hdr + hdr[i * 8 + 10] * 4;
        D_800F4EA0[i].unk4 = (u8 *)hdr + hdr[i * 8 + 12] * 4;
        D_800F4EA0[i].unk8 = (u8 *)hdr + hdr[i * 8 + 14] * 4;
        D_800F4EA0[i].unkC = (u8 *)hdr + hdr[i * 8 + 16] * 4;
        i++;
    } while (i < 10);

    func_80032AFC(0);

    D_800EC410.unk8246 = 6;
    D_800EC2A0_player.animData = D_800EC410.unk81A8;
    func_80015B50(&D_800EC2A0_player, D_800EC410.unk81A4);

    D_800EC2A0_player.dir.pad = 1;
    D_800EC2A0_player.height = 0x100;
    D_800EC2A0_player.cookies = 5;
    D_800F4E84 = 0;
    D_800EC2A0_player.animSpeed = 0x1000;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.unk118 = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.contact = 0;
    D_800EC2A0_player.flags = 0;
    D_800EC2A0_player.unkEC = 0;
    D_800EC2A0_player.idleTimer = 0;
    D_800EC2A0_player.unkFE = 0;
    D_800EC2A0_player.groundY = 0;
    *(s32 *)&D_800EC2A0_player.unk138 = 0;
    D_800EC2A0_player.stateFlags = 0;
    *(s32 *)D_800EC2A0_player.colour = 0xFFFFFF;
    *(s32 *)D_800EC2A0_player.colourTarget = 0xFFFFFF;

    D_800EC0D0_kakeruParams[0] = 0;
    D_800EC0D0_kakeruParams[1] = 0xAD;
    D_800EC0D0_kakeruParams[2] = -0x672;
    D_800EC0D0_kakeruParams[3] = -0x29E;
    D_800EC0D0_kakeruParams[4] = -0x690;
    D_800EC0D0_kakeruParams[5] = 0x500;
    D_800EC0D0_kakeruParams[6] = 1;
    D_800EC0D0_kakeruParams[7] = 0xC8;
    D_800EC0D0_kakeruParams[8] = 0x780;
    D_800EC0D0_kakeruParams[9] = 0x3F2;
    D_800EC0D0_kakeruParams[10] = 0x64;
    D_800EC0D0_kakeruParams[11] = 0x50;
    D_800EC0D0_kakeruParams[12] = 0x3C;
    D_800EC0D0_kakeruParams[13] = -0x76C;
    D_800EC0D0_kakeruParams[14] = -0x15AE;
    D_800EC0D0_kakeruParams[15] = -0x1158;
    D_800EC0D0_kakeruParams[16] = -0x78;
    D_800EC0D0_kakeruParams[17] = 0xA5A;

    D_800EC410.unk8244 = D_800EC410.unk8204[0] - 1;
    for (i = 0; i < (s32)D_800EC410.unk8244; i++) {
        tbl = D_800EC410.unk8204;
        func_80015D30(&D_800EC120[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    tbl = D_800EC410.unk8204;
    func_80099090((u8 *)tbl + tbl[i * 2 + 2] * 4);

    n = D_800EC410.unk8208[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410.unk8208;
        func_80015D30(&D_800F4CF0[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    n = D_800EC410.unk820C[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410.unk820C;
        func_80015D30(&D_800F46F0[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    return 0;
}
