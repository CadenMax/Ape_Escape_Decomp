#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
} Struct800BAE38;

typedef struct {
    u8 pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Struct800EC2A0;

extern Struct800BAE38 D_800BAE38;
extern Struct800EC2A0 D_800EC2A0_player;
extern u16 D_800AE9D0;
extern u32 D_800EC398;
extern u16 D_800BAE3E;
extern u8 D_800B4E40[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void func_8006D5E8(void *arg0);
extern void func_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_8006C394(void) {
    Vec3s16 sp10;
    Struct800EC2A0 *p;
    s32 i;
    s32 id;

    if (D_800BAE38.unk6 == 0) {
        D_800EC398 = 0xFFFFFF;
        return;
    }
    D_800BAE38.unk6--;
    switch (D_800BAE38.unk2) {
    case 1:
        i = 0;
        p = &D_800EC2A0_player;
        for (; i < 2; i++) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.x = (p->unk24 + ((D_800AE9D0 >> 8) & 0x7F)) - 0x40;
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.y = p->unk28 - ((D_800AE9D0 >> 10) + 0x40);
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.z = (p->unk2C + ((D_800AE9D0 >> 8) & 0x7F)) - 0x40;
            Effect_Spawn_80069918(0x24, &sp10);
            Effect_Spawn_80069918(3, &sp10);
        }
        break;
    case 2:
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp10.x = (D_800EC2A0_player.unk24 + ((D_800AE9D0 >> 8) & 0x3F)) - 0x20;
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp10.y = D_800EC2A0_player.unk28 - (((D_800AE9D0 >> 8) & 0x3F) + 0x20);
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp10.z = (D_800EC2A0_player.unk2C + ((D_800AE9D0 >> 8) & 0x3F)) - 0x20;
        Effect_Spawn_80069918(2, &sp10);
        id = 0x1C;
        if (D_800BAE38.unk6 & 1) {
            id = 7;
        }
        Effect_Spawn_80069918(id, &sp10);
        if ((D_800BAE3E & 3) == 0) {
            func_8006D5E8(&sp10);
        }
        break;
    case 3:
        if ((D_800BAE38.unk6 & 3) == 0) {
            func_80070BD0(D_800B4E40, 0, 0, 0x40);
        }
        break;
    }
}
