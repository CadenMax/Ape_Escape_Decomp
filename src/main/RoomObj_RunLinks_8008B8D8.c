#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
} Node;

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Thing;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
} Elem;

typedef struct {
    u8 pad0[0x214];
    Thing *unk214;
    u8 pad218[4];
    Elem *unk21C;
    Node *unk220;
} Unk800F4410;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12];
    u16 unk18;
    u8 pad1A[0x30 - 0x1A];
    s16 unk30;
} Arg;

extern Player D_800EC2A0_player;
extern Unk800F4410 D_800F4410_gameHi;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void RoomObj_LinkTrigger_8008BA60(Arg *, Node *, s32, s16);

s32 RoomObj_RunLinks_8008B8D8(Arg *arg0, s16 arg1) {
    s16 idx;
    s32 dist;
    Node *node;

    idx = arg0->unk30;
    if (idx < 0) {
        return 0;
    }
    {
        dist = Vec_Length_80046638(D_800EC2A0_player.posX - arg0->unk0, D_800EC2A0_player.posY - arg0->unk2, D_800EC2A0_player.posZ - arg0->unk4);
        arg0->unk18 &= ~0x100;
        do {
            node = &D_800F4410_gameHi.unk220[idx];
            switch (node->unk0) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
                break;
            case 3:
                RoomObj_LinkTrigger_8008BA60(arg0, node, dist, arg1);
                break;
            case 5:
                if (node->unk2 == 0x50 && node->unk4 >= 0 && node->unk6 >= 0) {
                    if ((D_800F4410_gameHi.unk214[node->unk4].unk18 & 0xF) == 1) {
                        D_800F4410_gameHi.unk21C[node->unk6].unkE = node->unk8;
                    } else {
                        D_800F4410_gameHi.unk21C[node->unk6].unkE = node->unkA;
                    }
                }
                break;
            }
            idx = node->unkE;
        } while (idx >= 0);
    }
    return 0;
}
