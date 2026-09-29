#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    s16 unk2C;
    char pad2E[0x44 - 0x2E];
    u16 unk44;
    char pad46[0x60 - 0x46];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x94 - 0x66];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    char pad9A[0xA8 - 0x9A];
    u16 unkA8;
    char padAA[0xB4 - 0xAA];
    s32 unkB4;
    char padB8[0xBC - 0xB8];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    char padC2[0xE0 - 0xC2];
    u32 unkE0;
    char padE4[4];
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void func_8014061C(Entity *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s16, s16, s16, s32, s32, s32);

void func_801407DC(Entity *entity) {
    s16 *dst;

    if (func_8005830C(entity, 0) == 6) {
        Obj_PlaySE_80055424(entity, 0x5F);
        func_8014061C(entity);
        return;
    }
    if (*(u16 *)((char *)entity + 0xE2) & 1) {
        func_80056DE4(entity, 0x53, 0x37, 0);
    }
    if (func_80055738(entity, entity->unkBC, entity->unkBE, entity->unkC0,
                      (s32)(entity->unkA8 << 16) >> 19) != 0) {
        func_8014061C(entity);
        return;
    }
    dst = &entity->unk60;
    dst[0] = entity->unk94;
    dst[1] = entity->unk96;
    dst[2] = entity->unk98;
    entity->unkE0 = (entity->unkE0 & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(entity);
    entity->unkB4 = func_80058240(entity, (s16)(entity->unk44 + 0x32), entity->unk24,
                                  (s16)(entity->unk28 - 0x1E), entity->unk2C, 1, 0x103);
}
