#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Obj;

typedef struct {
    char pad0[0x812E];
    u16 unk812E;
    char pad8130[0xF8];
    Obj *unk8228;
} GameState;

typedef struct {
    char pad0[0x24];
    VECTOR pos;
} Player;

extern GameState D_800EC410;
extern Player D_800EC2A0_player;
extern VECTOR D_800EC2C4;

extern void func_80032D58(s32, s32, s32);
extern void func_8013FE04(void);
extern void func_8013D000(void);
extern void func_800476B0(s32, s32, s32);

s32 func_8005BC30(void) {
    VECTOR old = D_800EC2C4;

    switch (D_800EC410.unk812E) {
    case 0x47:
        if (D_800EC410.unk8228->unk2 == 1) {
            func_80032D58(1, D_800EC410.unk812E, 2);
        } else {
            func_80032D58(-1, D_800EC410.unk812E, 2);
            func_8013FE04();
        }
        func_800476B0(D_800EC2A0_player.pos.vx - old.vx, D_800EC2A0_player.pos.vy - old.vy, D_800EC2A0_player.pos.vz - old.vz);
        break;
    case 0x4B:
        func_80032D58(1, D_800EC410.unk812E, 2);
        func_800476B0(D_800EC2A0_player.pos.vx - old.vx, D_800EC2A0_player.pos.vy - old.vy, D_800EC2A0_player.pos.vz - old.vz);
        break;
    case 0x56:
        func_80032D58(1, D_800EC410.unk812E, 1);
        func_800476B0(D_800EC2A0_player.pos.vx - old.vx, D_800EC2A0_player.pos.vy - old.vy, D_800EC2A0_player.pos.vz - old.vz);
        break;
    case 0x45:
        func_800476B0(D_800EC2A0_player.pos.vx - old.vx, D_800EC2A0_player.pos.vy - old.vy, D_800EC2A0_player.pos.vz - old.vz);
        break;
    case 0x30:
        func_80032D58(1, D_800EC410.unk812E, 2);
        func_800476B0(D_800EC2A0_player.pos.vx - old.vx, D_800EC2A0_player.pos.vy - old.vy, D_800EC2A0_player.pos.vz - old.vz);
        func_8013D000();
        break;
    }
    return 0;
}
