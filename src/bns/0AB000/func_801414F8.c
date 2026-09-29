#include "ctx.h"

typedef struct Obj {
    s16 unk0;
    s16 state;
    s16 index;
} Obj;

typedef struct Effect {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Effect;

typedef struct Glob {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
    u8 pad8134[0x8240 - 0x8134];
    Effect *unk8240;
    u8 pad8244[0x8294 - 0x8244];
    s32 unk8294;
} Glob;

typedef struct Player {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Player;

extern Glob D_800EC410;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8;
extern u16 D_800E6A7E;

extern void func_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 func_8009B880(void);
extern void func_8013FC74(void);
extern void func_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);

s32 func_801414F8(Obj *arg0) {
    Effect *e;
    s32 i, n;
    Effect *list;

    switch (arg0->state) {
    case 0:
        if (D_800EC2F8 == arg0->index) {
            arg0->state = 1;
            func_80086488(2, 0x28);
            func_8009B890(9);
        }
        break;
    case 1:
        if (func_8009B880() == 0) {
            func_80086488(0, 0);
            arg0->state = 3;
            func_8013FC74();
        }
        break;
    case 2:
        if (D_800EC2F8 == arg0->index) {
            arg0->state = 3;
            func_8013FC74();
        }
        break;
    case 3:
        if (D_800E6A7E == 1) {
            arg0->state = 5;
            func_8007B3D4(0xB);
            Game_Transition_8005D130(0x1F, D_800EC410.unk812E, D_800EC410.unk8132);
        }
        break;
    case 4:
        if (func_8009B880() == 0) {
            arg0->state = 5;
            func_80086488(0, 0);
            func_8007B3D4(0xB);
            n = D_800EC410.unk8294;
            list = D_800EC410.unk8240;
            for (i = 0; i < n; i++) {
                e = &list[i];
                if (e->type == 3) {
                    e->type = 0;
                    e->x = D_800EC2A0_player.x;
                    e->y = D_800EC2A0_player.y;
                    e->z = D_800EC2A0_player.z;
                    e->unk10 = 0x800;
                    e->unk14 = 0x200;
                    e->unk18 = 0x200;
                    e->unk1C = 0x200;
                    e->unk20 = 0x56;
                    e->unk24 = 0;
                    break;
                }
            }
        }
        break;
    case 5:
        break;
    }
    return 0;
}
