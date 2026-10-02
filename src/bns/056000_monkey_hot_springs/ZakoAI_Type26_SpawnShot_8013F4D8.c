#include "ctx.h"
#include "zakoshots.h"

typedef struct Ent {
    u8 pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    u8 pad2E[0xAC - 0x2E];
    s16 heading;                        // 0xAC Zako.heading
    u8 padAE[0xCB - 0xAE];
    u8 slot;                            // 0xCB Zako.slot (own index in D_800E6A20_zako)
} Ent;

extern ZakoType26Shot D_801412E0_type26Shots[];
extern s32 ZakoAI_Type26_FindFreeShot_8013F49C(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void Obj_PlaySE_80055424(Ent *, s32);

void ZakoAI_Type26_SpawnShot_8013F4D8(Ent *z, s32 height, s16 dist) {
    ZakoType26Shot *shot;
    s32 idx;
    s16 cosA;
    s16 sinA;

    idx = ZakoAI_Type26_FindFreeShot_8013F49C();
    if (idx != -1) {
        shot = &D_801412E0_type26Shots[idx];
        cosA = func_8002FC40(z->heading);
        sinA = func_8002FB70(z->heading);
        shot->x = z->posX + ((cosA * dist) >> 12);
        shot->y = z->posY - height;
        shot->z = z->posZ + ((sinA * dist) >> 12);
        shot->vx = cosA / 48;
        shot->vz = sinA / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = (s8)z->slot;
        Obj_PlaySE_80055424(z, 0x77);
    }
}
