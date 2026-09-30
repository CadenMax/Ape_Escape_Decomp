#include "ctx.h"
#include "player.h"

typedef struct Entity {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0xB0 - 0x66];
    s16 unkB0;
} Entity;

extern s32 D_800EC2C8;
extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern int abs(int);

void func_8013D538(Entity *arg0) {
    s32 diff;

    diff = (D_800EC2C8 - arg0->unk28) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            arg0->unk28 = arg0->unk28 + 0xC;
        } else if (diff < 0) {
            arg0->unk28 = arg0->unk28 - 0xC;
        }
    }
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->unk24), (s16) (D_800EC2A0_player.posZ - arg0->unk2C), 0, arg0->unkB0);
    arg0->unk24 = arg0->unk24 + ((arg0->unk60 * 35) >> 12);
    arg0->unk2C = arg0->unk2C + ((arg0->unk64 * 35) >> 12);
}
