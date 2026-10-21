#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // fade frame counter in state 1
    s16 watchEntry;                     // spawn entry whose state 1 starts the fade (event camera 0, loop SE 0x66 stopped)
    u8 padA[0xC];
    s16 loopSE;                         // handle of loop SE 0x66
} Ctrl;

typedef struct {
    SVECTOR rot;
    s32 x, y, z;
} Spawn;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern Player D_800EC2A0_player;

extern void EventCam_Start_8004D3BC(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_ZapBarrierUpdate_80143158(Ctrl *p) {
    SVECTOR a;
    SVECTOR b;
    Spawn s;
    RoomObj *sp;
    Eff *e;
    Mechanism *u;
    s32 i;

    sp = &D_800EC410_game.roomObjs[p->roomObj];

    switch (p->state) {
    case 0:
        u = &D_800EC410_game.mechanisms[p->watchEntry];
        if (u->state == 1) {
            p->state = 1;
            p->timer = 0;
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
            Sound_StopSE_80088144(0x66, p->loopSE);
        }

        a.vz = b.vz = sp->z;
        a.vy = b.vy = sp->y - sp->sizeY + 0x80;
        a.vx = sp->x + (sp->sizeX - 0xC0);
        b.vx = sp->x - (sp->sizeX - 0xC0);
        Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        s.rot.vx = sp->x;
        s.rot.vy = sp->y - sp->sizeY + 0x80;
        s.rot.vz = sp->z;
        Sound_SetSEPosVolume_80087C0C(0x66, p->loopSE, 0x1800, &s);

        if (((D_800EC2C4_playerPosX - sp->x) < 0 ? -(D_800EC2C4_playerPosX - sp->x) : (D_800EC2C4_playerPosX - sp->x)) <= sp->sizeX &&
            ((D_800EC2CC_playerPosZ - sp->z) < 0 ? -(D_800EC2CC_playerPosZ - sp->z) : (D_800EC2CC_playerPosZ - sp->z)) <= sp->sizeZ) {
            s.rot.vy = 0;
            s.rot.vx = 0;
            s.rot.vz = -0x1000;
            s.x = D_800EC2A0_player.posX;
            s.y = D_800EC2A0_player.posY;
            s.z = D_800EC2A0_player.posZ + 0x40;
            e = Collision_AllocShape_80072280();
            if (e != 0) {
                e->rot = s.rot;
                e->x = s.x;
                e->y = s.y;
                e->z = s.z;
                e->radius = 0x80;
                e->unk24 = 0x401;
                e->flags = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
        break;
    case 1:
        if (++p->timer > 0x48) {
            p->timer = 0;
            p->state = 2;
            break;
        }

        if (p->timer % 9 == 0) {
            Sound_PlaySE_800878D0(0x75);
        }

        // fixed world spot (x 0x800, z -0x600..-0xA00), not this object's position as in state 0
        for (i = 0; i < 8 - p->timer / 9; i++) {
            a.vx = b.vx = 0x800;
            a.vz = -0x600;
            b.vz = -0xA00;
            a.vy = b.vy = -0x5A00 - ((i + 1) << 10) / 9;
            Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
            Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        }
        break;
    case 2:
        break;
    }

    return 0;
}
