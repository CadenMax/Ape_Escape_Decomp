#include "ctx.h"
#include "player.h"

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    s16 unk60;
    u8 pad62[0x64 - 0x62];
    s16 unk64;
    u8 pad66[0x7F - 0x66];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    u16 *unk88;
} Entity;

extern Player D_800EC2A0_player;

extern void func_8013D208(Entity *, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_8005815C(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013D468(Entity *arg0) {
    s32 ang;
    u16 base;

    base = arg0->unk88[arg0->unk7F * 2];
    if ((s32) arg0->unk5C < (s32) (base + 0x2C)) {
        func_8013D208(arg0, 300);
        return;
    }
    if (arg0->unk5C == base + 0x2D) {
        ang = Math_AngleXZ_80046360(arg0->unk60, arg0->unk64);
        ang = (ang + 0x1638) % 4096;
        func_8005815C(arg0, 300,
                      (s16) (D_800EC2A0_player.posX - ((func_8002FC40(ang) * 100) >> 12)),
                      (s16) (D_800EC2A0_player.posY + 100),
                      (s16) (D_800EC2A0_player.posZ - ((func_8002FB70(ang) * 100) >> 12)),
                      0, 0x100);
    }
}
