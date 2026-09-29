#include "ctx.h"

typedef struct Obj {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u8 unk14[0x24];
} Obj;

typedef struct Node {
    /* 0x00 */ u8 unk00[0x12];
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18[8];
} Node;

typedef struct Actor {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
} Actor;

typedef struct Cam {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
} Cam;

typedef struct Table {
    /* 0x0000 */ u8 unk0000[0x8214];
    /* 0x8214 */ Obj *unk8214;
} Table;

extern Node *D_800B4E24;
extern Table D_800EC410;
extern Cam D_800EC2A0_player;
extern void func_8008FD10(s16, Actor *);

s32 func_8013DFAC(Actor *arg0) {
    Obj *obj;
    s16 tmp;
    s32 idx;
    s32 idx2;

    obj = &D_800EC410.unk8214[arg0->unk04];
    switch (arg0->unk02) {
    case 0:
        if (D_800EC2A0_player.unk24 >= obj->unk00 - obj->unk06 &&
            obj->unk00 + obj->unk06 >= D_800EC2A0_player.unk24 &&
            D_800EC2A0_player.unk2C >= obj->unk04 - obj->unk0A &&
            obj->unk04 + obj->unk0A >= D_800EC2A0_player.unk2C &&
            D_800EC2A0_player.unk28 >= obj->unk02 - obj->unk08 &&
            obj->unk02 >= D_800EC2A0_player.unk28) {
            idx = obj->unk0E;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0;
            }
        }
        break;
    case 1:
        if (arg0->unk06 >= arg0->unk0E) {
            func_8008FD10(arg0->unk0C, arg0);
        }
        tmp = (s16)(arg0->unk06 + 0x20);
        arg0->unk06 = tmp;
        if (arg0->unk10 < tmp) {
            arg0->unk02 = 2;
            idx = obj->unk0E;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0;
            }
            obj->unk12 = obj->unk12 & 0xF0FF;
        } else {
            idx2 = obj->unk0E;
            obj->unk02 = (s16)(obj->unk02 + 0x20);
            if (idx2 >= 0) {
                D_800B4E24[idx2].unk12 += 0x20;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
