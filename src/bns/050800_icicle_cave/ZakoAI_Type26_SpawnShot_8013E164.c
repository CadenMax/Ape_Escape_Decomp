#include "ctx.h"
#include "zakoshots.h"

typedef struct Actor {
    char pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    char pad2E[0xAC - 0x2E];
    s16 heading;                        // 0xAC Zako.heading
    char padAE[0xCB - 0xAE];
    s8 slot;                            // 0xCB Zako.slot (own index in D_800E6A20_zako)
} Actor;

extern ZakoType26Shot D_801421D0_type26Shots[];

extern s32 ZakoAI_Type26_FindFreeShot_8013E128(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void Obj_PlaySE_80055424(Actor *, s32);

void ZakoAI_Type26_SpawnShot_8013E164(Actor *actor, s32 height, s16 dist) {
    ZakoType26Shot *shot;
    s32 idx;
    s16 cosA;
    s16 sinA;

    idx = ZakoAI_Type26_FindFreeShot_8013E128();
    if (idx != -1) {
        shot = &D_801421D0_type26Shots[idx];
        cosA = func_8002FC40(actor->heading);
        sinA = func_8002FB70(actor->heading);
        shot->x = actor->posX + ((cosA * dist) >> 12);
        shot->y = actor->posY - height;
        shot->z = actor->posZ + ((sinA * dist) >> 12);
        shot->vx = cosA / 48;
        shot->vz = sinA / 48;
        shot->vy = -0x28;
        shot->timer++;
        shot->owner = actor->slot;
        Obj_PlaySE_80055424(actor, 0x77);
    }
}
