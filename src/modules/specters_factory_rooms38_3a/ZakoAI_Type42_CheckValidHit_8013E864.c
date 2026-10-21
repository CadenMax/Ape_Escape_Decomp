#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 Zako.posX
    u8 pad28[0x2C - 0x28];
    s32 posZ;                           // 0x2C Zako.posZ
    u8 pad30[0x50 - 0x30];
    u32 contact;                        // 0x50 Zako.contact
} Entity;

typedef struct Thing {
    u8 pad0[0x24];
    s16 unk24;
} Thing;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern Thing *Collision_GetShape_800721D0(s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

s32 ZakoAI_Type42_CheckValidHit_8013E864(Entity *self) {
    if ((self->contact >> 0x1C) == 0xB) {
        if (Player_WithinXZ_80057114(self->posX, self->posZ, 0x1200) != 0) {
            if ((Collision_GetShape_800721D0(((u16) self->contact) & 0xFFF)->unk24 & 0xFF00) == 0x800) {
                return 1;
            }

            Obj_PlaySE_80055424(self, 0x67);
            return 0;
        }
    }

    return 0;
}
