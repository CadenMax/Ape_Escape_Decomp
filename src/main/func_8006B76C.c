#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

typedef struct {
    u32 unk0;
    u8 pad4[0x812A];
    u16 unk812E;
} Struct_EC410;

extern Struct_EC410 D_800EC410;
extern Player D_800EC2A0_player;

extern void func_8013F0C0(void);
extern void func_800A3820(void *arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006B76C(void) {
    Vec4s sp10;
    Vec4s sp18;

    if (D_800EC410.unk812E == 2) {
        func_8013F0C0();
        return;
    }
    if (D_800EC410.unk0 & 1) {
        func_800A3820(&sp18, 0, 8);
        sp18.x = D_800EC2A0_player.posX - (D_800EC2A0_player.moveX * 2);
        sp18.y = D_800EC2A0_player.posY - 0x20;
        sp18.z = D_800EC2A0_player.posZ - (D_800EC2A0_player.moveZ * 2);
        sp10 = sp18;
        Effect_Spawn_80069918(4, &sp10);
    }
}
