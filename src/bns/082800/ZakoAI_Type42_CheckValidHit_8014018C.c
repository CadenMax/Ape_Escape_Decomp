#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x20];
    u32 unk50;
} Entity;

typedef struct EntityInfo {
    char unk00[0x24];
    s16 unk24;
} EntityInfo;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern EntityInfo *Collision_GetShape_800721D0(s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

s32 ZakoAI_Type42_CheckValidHit_8014018C(Entity *arg0) {
    if (((arg0->unk50 >> 0x1C) == 0xB) && (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x1200) != 0)) {
        if ((Collision_GetShape_800721D0((u16)arg0->unk50 & 0xFFF)->unk24 & 0xFF00) == 0x800) {
            return 1;
        }
        Obj_PlaySE_80055424(arg0, 0x67);
        return 0;
    }
    return 0;
}
