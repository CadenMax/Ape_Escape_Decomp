#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    VECTOR pos;
    char pad34[0x10];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x10];
    s16 unk5C;
    char pad5E[0x20];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    char pad81[7];
    u16 *unk88;
    char pad8C[8];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[4];
    s16 unkA4;
    char padA6[0xE];
    s32 unkB4;
    char padB8[0x28];
    u32 unkE0;
} Entity;

extern s32 func_8013D1CC(void);
extern void func_80051EB8(Entity *, s32);
extern void func_8013D000(Entity *);
extern void func_80058154(Entity *, s16);
extern void func_8013D2DC(Entity *);
extern void func_8013D378(Entity *);
extern s32 func_8005656C(Entity *, s16, s32, s16, s16);
extern void func_80055C20(Entity *, s32);
extern void func_80055DE0(Entity *, s32, s32);
extern void func_80055480(Entity *);
extern s32 func_8005830C(Entity *, s32);
extern void func_8013D33C(Entity *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_80058240(Entity *, s16, s16, s16, s16, s16, s16);
extern void func_80056148(Entity *, s32);
extern s32 func_800572EC(Entity *);
extern void func_8013D3D8(Entity *);

void func_8013D484(Entity *entity) {
    if (((entity->unkE0 >> 3) & 1) == 0) {
        if (func_8013D1CC() != 0) {
            func_80051EB8(entity, 0);
            return;
        }
        func_8013D000(entity);
        entity->unkE0 |= 8;
    }

    func_80058154(entity, entity->unk44);

    if (((entity->unkE0 >> 20) & 1) != 0) {
        func_8013D2DC(entity);
        entity->unkE0 &= 0xFFEFFFFF;
    }

    func_8013D378(entity);

    switch (entity->unk80) {
    case 1:
        if (func_8005656C(entity, entity->unk9A, entity->pos.vy, entity->unk9E, entity->unkA4) == 0) {
            func_80055C20(entity, 0xE);
        } else {
            func_80055DE0(entity, 0xE, 0);
        }
        func_80055480(entity);
        if (func_8005830C(entity, 0) == 6) {
            if (entity->unk7E == 0x69) {
                func_8013D33C(entity);
            } else {
                entity->unk80 = 3;
                Obj_Countdown_800558AC(entity, 0x3C);
            }
        } else {
            entity->unkB4 = func_80058240(entity, entity->unk44 + 0x32, entity->pos.vx,
                                          entity->pos.vy - (entity->unk46 >> 1), entity->pos.vz,
                                          entity->unk48, entity->unk4A);
        }
        break;
    case 3:
        func_80056148(entity, 0xE);
        func_80055480(entity);
        if (Obj_Countdown_800558AC(entity, -1) == 0) {
            entity->unk80 = 1;
        }
        break;
    case 2:
        if (func_800572EC(entity) != 0) {
            entity->unk98 = 0;
            entity->unk96 = 0;
            entity->unk94 = 0;
            entity->unk80 = 1;
            entity->unk7F = 0;
            entity->unk5C = *entity->unk88;
        }
        break;
    }

    func_8013D3D8(entity);
}
