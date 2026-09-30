#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 timer;
    s16 x;
    s16 y;
    s16 z;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Ent;

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Obj;

extern u16 D_800AE9D0_rand1;
extern Player D_800EC2A0_player;
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern u32 func_800303E0(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

s32 Gimmick_GeyserUpdate_801409B0(Ent *ent) {
    SVECTOR sp10;
    SVECTOR sp18;
    s32 i;
    s32 dx;
    s32 dz;
    s16 y;
    Obj *obj;

    switch (ent->state) {
    case 0:
        ent->timer++;
        if (ent->unk14 < ent->timer) {
            ent->timer = 0;
            ent->state = 1;
        }
        break;
    case 1:
        ent->timer++;
        if (ent->timer >= 0x15) {
            ent->timer = 0;
            ent->state = 2;
            ent->unk12 = Sound_PlayLooped_800879B8(1, 0xB2);
        }
        sp10.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        sp10.vy = ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20);
        sp10.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        Effect_Spawn_80069918(5, &sp10);
        break;
    case 2:
        ent->timer++;
        if (ent->timer >= 0xD) {
            ent->state = 3;
            break;
        }
        Sound_SetSEPosVolume_80087C0C(0xB2, ent->unk12, 0x1000, &ent->x);
        for (i = 0; i < ent->timer; i++) {
            sp10.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            sp10.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            sp10.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &sp10);
        }
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                sp18.vx = D_800EC2A0_player.posX - ent->x;
                sp18.vy = D_800EC2A0_player.posY - ent->y;
                sp18.vz = D_800EC2A0_player.posZ - ent->z;
                func_80030200(&sp18, &sp18);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = sp18;
                    obj->unk00 = ent->x;
                    obj->unk04 = ent->y;
                    obj->unk08 = ent->z;
                    obj->unk20 = 0x80;
                    obj->unk24 = 1;
                    obj->unk26 = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    case 3:
        ent->timer -= 2;
        if (ent->timer < 0) {
            ent->timer = 0;
            ent->state = 0;
            ent->unk14 = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) * 30;
            Sound_StopSE_80088144(0xB2, ent->unk12);
            break;
        }
        Sound_SetSEPosVolume_80087C0C(0xB2, ent->unk12, 0x1000, &ent->x);
        for (i = 0; i < ent->timer; i++) {
            sp10.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            sp10.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            sp10.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &sp10);
        }
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                sp18.vx = D_800EC2A0_player.posX - ent->x;
                sp18.vy = D_800EC2A0_player.posY - ent->y;
                sp18.vz = D_800EC2A0_player.posZ - ent->z;
                func_80030200(&sp18, &sp18);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = sp18;
                    obj->unk00 = ent->x;
                    obj->unk04 = D_800EC2A0_player.posY;
                    obj->unk08 = ent->z;
                    obj->unk20 = 0xC4;
                    obj->unk24 = 1;
                    obj->unk26 = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    }
    return 0;
}
