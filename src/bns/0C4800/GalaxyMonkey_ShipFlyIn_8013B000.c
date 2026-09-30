#include "ctx.h"

typedef struct {
    u8 unk0[0xD];
    u8 unkD;
    u8 unkE;
    u8 unkF[0x29];
} StructA;

typedef struct {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x1C];
    s16 unk4C;
    u8 unk4E[0x12];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
} StructB;

extern StructA D_8013FC48[];
extern StructB D_8013FDB0_ships[];

extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void GalaxyMonkey_DrawShip_8013AF54(StructB *);

void GalaxyMonkey_ShipFlyIn_8013B000(s32 player) {
    StructA *st;
    StructB *ship;
    s32 old;
    s32 next;
    s32 delta;

    st = &D_8013FC48[player];
    ship = &D_8013FDB0_ships[player];

    switch (st->unkE) {
    case 0:
        old = ship->unk24;
        next = Math_StepToward_800463C4(old, 0, 0x10);
        if (old == next) {
            st->unkE = 1;
        }
        ship->unk24 = next;
        break;
    case 1:
        delta = 0x200;
        if (player == 0) {
            delta = -0x200;
        }
        ship->unk24 = Math_StepToward_800463C4(ship->unk24, delta, 0x10);
        ship->unk28 = Math_StepToward_800463C4(ship->unk28, 0x3D8, 0x10);
        ship->unk2C = Math_StepToward_800463C4(ship->unk2C, 0xA40, 0x10);
        ship->unk60 = Math_StepToward_800463C4(ship->unk60, 0, 0x3F);
        ship->unk62 = Math_StepToward_800463C4(ship->unk62, -0x1000, 0x3F);
        ship->unk64 = Math_StepToward_800463C4(ship->unk64, 0, 0x3F);
        ship->unk68 = Math_StepToward_800463C4(ship->unk68, 0, 0x3F);
        ship->unk6A = Math_StepToward_800463C4(ship->unk6A, 0, 0x3F);
        ship->unk6C = Math_StepToward_800463C4(ship->unk6C, 0x1000, 0x3F);
        if (ship->unk2C == 0xA40) {
            st->unkD = 3;
            ship->unk4C = 0xB4;
        }
        break;
    default:
        return;
    }
    GalaxyMonkey_DrawShip_8013AF54(ship);
}
