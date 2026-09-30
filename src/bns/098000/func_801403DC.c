#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Arg;

typedef struct RoomObj {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x1E];
} RoomObj;

extern Game D_800EC410;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8006AAC0(RoomObj *, s32, s32);
extern s32 func_80046638(s32, s32, s32);

s32 func_801403DC(Arg *arg0) {
    RoomObj *e;
    s32 unused[2];

    if (((Arg *)D_800EC410.spawnEntries)->unk2 == 5) {
        return 0;
    }
    if (D_800EC410.gameMode == 0x13) {
        return 0;
    }
    e = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        break;
    case 1:
        arg0->unk2 = 3;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        e->unk18 |= 0x8000;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].areaMask = 0;
            func_8006AAC0(e, e->unkE, 1);
        }
        break;
    case 2:
        if (func_80046638(D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xA00, D_800EC2A0_player.posZ - 0xD00) < 0x9D0) {
            if (D_800EC2A0_player.posY >= -0xC2F) {
                e->unk18 &= 0x7FFF;
                if (e->unkE >= 0) {
                    D_800B4E24[e->unkE].areaMask = 0xFFFF;
                }
                arg0->unk2 = 3;
            }
        }
        break;
    }
    return 0;
}
