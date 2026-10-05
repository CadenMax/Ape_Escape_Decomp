#include "ctx.h"
#include "gadget.h"
#include "player.h"
#include "game.h"

typedef struct { u8 unk0[0x10]; } Struct16;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern KakeruParams D_800EC0D0_kakeruParams;
extern GadgetModel D_800EC120_gadgetModels[];
extern Struct16 D_800F4CF0_itemModels[];
extern Struct16 D_800F46F0_monkeyAttachModels[];
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];
extern s16 D_800F4E84_hudPanelsUnk14;

extern void Player_SetIdleAnim_80032AFC(s32);
extern void Model_BindWide_80015B50(Player *, void *);
extern void Model_BindRigid_80015D30(void *, void *);
extern void TimeNet_InitModel_80099090(void *);

s32 Player_Init_8003274C(void) {
    u16 *hdr;
    s32 i;
    s32 n;
    u16 *tbl;

    hdr = (u16 *)0x80103000;
    i = 0;

    D_800EC410_game.playerModel = (u8 *)hdr + hdr[2] * 4;
    D_800EC410_game.gadgetModels = (u16 *)((u8 *)hdr + hdr[4] * 4);
    D_800EC410_game.itemModelTable = (s32 *)((u8 *)hdr + hdr[6] * 4);
    D_800EC410_game.monkeyAttachModelTable = (s32 *)((u8 *)hdr + hdr[8] * 4);
    D_800EC410_game.playerAnim = (s32)((u8 *)hdr + hdr[10] * 4);

    do {
        D_800F4EA0_playerAnimSets[i].frames = (s32)((u8 *)hdr + hdr[i * 8 + 10] * 4);
        D_800F4EA0_playerAnimSets[i].states = (PlayerAnimState *)((u8 *)hdr + hdr[i * 8 + 12] * 4);
        D_800F4EA0_playerAnimSets[i].transitions = (s32)((u8 *)hdr + hdr[i * 8 + 14] * 4);
        D_800F4EA0_playerAnimSets[i].script = (s32)((u8 *)hdr + hdr[i * 8 + 16] * 4);
        i++;
    } while (i < 10);

    Player_SetIdleAnim_80032AFC(0);

    D_800EC410_game.unk8246 = 6;
    D_800EC2A0_player.animData = D_800EC410_game.playerAnim;
    Model_BindWide_80015B50(&D_800EC2A0_player, D_800EC410_game.playerModel);

    D_800EC2A0_player.dir.pad = 1;
    D_800EC2A0_player.height = 0x100;
    D_800EC2A0_player.cookies = 5;
    D_800F4E84_hudPanelsUnk14 = 0;
    D_800EC2A0_player.animSpeed = 0x1000;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.prevVelY = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.contact = 0;
    D_800EC2A0_player.flags = 0;
    D_800EC2A0_player.surface = 0;
    D_800EC2A0_player.idleTimer = 0;
    D_800EC2A0_player.squashTimer = 0;
    D_800EC2A0_player.groundY = 0;
    *(s32 *)&D_800EC2A0_player.area = 0;
    D_800EC2A0_player.stateFlags = 0;
    *(s32 *)D_800EC2A0_player.colour = 0xFFFFFF;
    *(s32 *)D_800EC2A0_player.colourTarget = 0xFFFFFF;

    D_800EC0D0_kakeruParams.vrsn = 0;
    D_800EC0D0_kakeruParams.gravt = 0xAD;
    D_800EC0D0_kakeruParams.jump1 = -0x672;
    D_800EC0D0_kakeruParams.jump2 = -0x29E;
    D_800EC0D0_kakeruParams.jump3 = -0x690;
    D_800EC0D0_kakeruParams.jump4 = 0x500;
    D_800EC0D0_kakeruParams.flyT = 1;
    D_800EC0D0_kakeruParams.tobim = 0xC8;
    D_800EC0D0_kakeruParams.jumpm = 0x780;
    D_800EC0D0_kakeruParams.runsp = 0x3F2;
    D_800EC0D0_kakeruParams.jusp1 = 0x64;
    D_800EC0D0_kakeruParams.jusp2 = 0x50;
    D_800EC0D0_kakeruParams.jusp3 = 0x3C;
    D_800EC0D0_kakeruParams.tobup = -0x76C;
    D_800EC0D0_kakeruParams.tobjp = -0x15AE;
    D_800EC0D0_kakeruParams.tobnp = -0x1158;
    D_800EC0D0_kakeruParams.tobdm = -0x78;
    D_800EC0D0_kakeruParams.toblt = 0xA5A;

    D_800EC410_game.gadgetModelCount = D_800EC410_game.gadgetModels[0] - 1;
    for (i = 0; i < (s32)D_800EC410_game.gadgetModelCount; i++) {
        tbl = D_800EC410_game.gadgetModels;
        Model_BindRigid_80015D30(&D_800EC120_gadgetModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    tbl = D_800EC410_game.gadgetModels;
    TimeNet_InitModel_80099090((u8 *)tbl + tbl[i * 2 + 2] * 4);

    n = D_800EC410_game.itemModelTable[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410_game.itemModelTable;
        Model_BindRigid_80015D30(&D_800F4CF0_itemModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    n = D_800EC410_game.monkeyAttachModelTable[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410_game.monkeyAttachModelTable;
        Model_BindRigid_80015D30(&D_800F46F0_monkeyAttachModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    return 0;
}
