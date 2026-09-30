#include "ctx.h"
#include "monkey.h"
#include "player.h"
#include "camera.h"
#include "gadget.h"

typedef struct UnkEntry {
    s8 unk0[0x1C];
    void *unk1C;
} UnkEntry;

typedef struct Unk8290 {
    UnkEntry *unk0;
    s32 unk4;
} Unk8290;

extern void *func_8008C0E0(s32);
extern void Mem_ZeroWords_80032728(void *, s32);
extern void *D_800A8B30_demoInput;
extern Unk8290 D_800A8290_rooms[];
extern Monkey D_800E55C0_monkeys[];
extern u8 D_800E6A20_zako[];
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800E6980_camZoneBox[];
extern Gadgets D_800F51E0_gadgets;
extern Player D_800EC2A0_player;

// // Allocates the 0x7800-byte room buffer (func_8008C0E0) into D_800A8B30_demoInput and D_800A8290_rooms[room].unk0->unk1C, then zeroes the 8 monkeys, the player, 16 zako slots, CameraCtl, D_800E6980_camZoneBox and the gadgets. Callers: Title_Main, DebugMinigameMenu_Main.
s32 Game_ResetActors_80010B50(s32 room) {
    void *buf;
    s32 i;
    Monkey *m;
    u8 *zako;

    buf = func_8008C0E0(0x7800);
    D_800A8B30_demoInput = buf;
    D_800A8290_rooms[room].unk0->unk1C = buf;
    i = 0;
    m = D_800E55C0_monkeys;
    while (i < 8) {
        Mem_ZeroWords_80032728(m, 0x94);
        i++;
        m++;
    }
    Mem_ZeroWords_80032728(&D_800EC2A0_player, 0x53);
    i = 0;
    zako = D_800E6A20_zako;
    while (i < 0x10) {
        Mem_ZeroWords_80032728(zako, 0x39);
        i++;
        zako += 0xE4;
    }
    Mem_ZeroWords_80032728(&D_800E6990_cameraCtl, 0x1F);
    Mem_ZeroWords_80032728(D_800E6980_camZoneBox, 4);
    Mem_ZeroWords_80032728(&D_800F51E0_gadgets, 0x2A);
    return 0;
}
