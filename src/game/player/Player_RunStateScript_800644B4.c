#include "ctx.h"
#include "player.h"
#include "gadget.h"

typedef struct Eff {
    s32 x;                              // 0x00 shape position x
    s32 y;                              // 0x04 shape position y
    s32 z;                              // 0x08 shape position z
    s32 moveX;                          // 0x0C shape velocity x
    s32 moveY;                          // 0x10 shape velocity y
    s32 moveZ;                          // 0x14 shape velocity z
    SVECTOR unk18;
    s16 radius;                         // 0x20 shape radius
    s16 height;                         // 0x22 shape height
    s16 unk24;
    s16 flags;                          // 0x26 shape flags (CollisionShape.flags)
} Eff;

typedef struct Game4410 {
    u8 pad0[0x15A];
    u16 unk15A;
} Game4410;

typedef struct AnimEntry {
    u16 start;                          // 0x00 first frame (PlayerAnimState.start)
    u16 pad2;
    s32 pad4;
} AnimEntry;

typedef struct Payload {
    signed char x;
    signed char y;
    signed char z;
    signed char radius;                 // 0x03 hit sphere radius / 8
    u8 yaw;                             // 0x04 horizontal angle (<< 4) of the direction: x = rsin(yaw) * rcos(pitch), z = -rcos(yaw) * rcos(pitch)
    u8 pitch;                           // 0x05 vertical angle (<< 4) of the direction: y = rsin(pitch), scales both horizontal parts by rcos(pitch)
    u8 pad6[2];
    u16 unk8;
    u16 flags;                          // 0x0A written to the shape's flags
} Payload;

extern Player D_800EC2A0_player;
extern Game4410 D_800F4410_gameHi;
extern Gadgets D_800F51E0_gadgets;
extern MATRIX D_800F47F0_poseMats;
extern s32 (*D_800B035C_playerScriptCallbacks[])(void);
extern void (*D_800B048C_playerActions[])(void);

extern void Sound_PlaySE_800878D0(s32);
extern void Player_PlaySE_800689CC(s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void ApplyMatrixSV(MATRIX *, void *, void *);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Gadget_SpawnHitSpheres_8007C4C8(void *, s32, s32, s32);

// Per-state script interpreter for Spike: its opcodes include 4 (call from
// D_800B035C_playerScriptCallbacks) and 5 (run a player action from D_800B048C_playerActions).
void Player_RunStateScript_800644B4(AnimEntry *tbl, u8 *script) {
    SVECTOR sv;
    Player *pl;
    Game4410 *g;
    Gadgets *cam;
    MATRIX *m;
    MATRIX *m3;
    s32 (**tb)(void);
    u8 *p;
    s32 off;
    Payload *q;
    Eff *o;
    Eff *o3;
    Eff *o7;
    Payload *q3;
    Payload *q6;
    s32 s;
    s32 id;
    signed long long matrixBase;

    pl = &D_800EC2A0_player;
    tb = D_800B035C_playerScriptCallbacks;
    m = &D_800F47F0_poseMats;
    g = &D_800F4410_gameHi;
    cam = &D_800F51E0_gadgets;
    //  Keep the address addition wide: GCC 2.8.1 then rematerializes the
    // high half and uses addiu for D_800F47F0_poseMats in case 3.
    matrixBase = 0x800F0000LL;
    p = script;
    off = 4;
    // goto loop, not while: a real loop goes through loop.c and changes the register
    // allocation -- needed for the byte match
loop:
    if (p[0] != 0xFF) {
        id = p[0];
        if (id == pl->state && p[1] + tbl[id % 128].start == pl->animFrame && pl->animFrac == 0) {
            switch (p[2]) {
            case 1:
                Sound_PlaySE_800878D0(p[3]);
                break;
            case 8:
                Player_PlaySE_800689CC(p[3]);
                break;
            case 2:
                o = Collision_AllocShape_80072280();
                if (o != 0) {
                    q = (Payload *)(script + off);
                    sv.vx = q->x * 8;
                    sv.vy = q->y * 8;
                    sv.vz = q->z * 8;
                    ApplyMatrixSV(m, &sv, &sv);
                    o->x = pl->posX + sv.vx;
                    o->y = pl->posY + sv.vy;
                    o->z = pl->posZ + sv.vz;
                    o->radius = q->radius * 8;
                    s = rsin(q->yaw << 4);
                    sv.vx = s * rcos(q->pitch << 4) / 4096;
                    sv.vy = rsin(q->pitch << 4);
                    sv.vz = -rcos(q->yaw << 4) * rcos(q->pitch << 4) / 4096;
                    ApplyMatrixSV(m, &sv, &o->unk18);
                    o->unk24 = q->unk8;
                    o->flags = q->flags;
                    Collision_Set_80071EA4(6, o, pl);
                }
                break;
            case 3:
                if (g->unk15A != 0xB && pl->cookies > 0) {
                    o3 = Collision_AllocShape_80072280();
                    if (o3 != 0) {
                        q3 = (Payload *)(script + off);
                        o3->unk18 = pl->dir;
                        m3 = (MATRIX *)(u32)(matrixBase + 0x47F0);
                        sv.vx = q3->x * 8;
                        sv.vy = q3->y * 8;
                        sv.vz = q3->z * 8;
                        ApplyMatrixSV(m3, &sv, &sv);
                        o3->x = pl->posX + sv.vx;
                        o3->y = pl->posY + sv.vy;
                        o3->z = pl->posZ + sv.vz;
                        o3->radius = q3->radius * 8;
                        Collision_Set_80071EA4(8, o3, pl);
                        o3->unk24 = 0x100;
                        o3->flags = 0;
                    }
                }
                break;
            case 7:
                if (g->unk15A != 0xB && pl->cookies > 0) {
                    o7 = Collision_AllocShape_80072280();
                    if (o7 != 0) {
                        o7->unk18 = pl->dir;
                        o7->x = cam->netPos.vx;
                        o7->y = cam->netPos.vy;
                        o7->z = cam->netPos.vz;
                        o7->radius = ((Payload *)(script + off))->radius * 8;
                        Collision_Set_80071EA4(8, o7, pl);
                        o7->unk24 = 0x100;
                        o7->flags = 0;
                    }
                }
                break;
            case 4:
                tb[p[3]]();
                break;
            case 5:
                D_800B048C_playerActions[p[3]]();
                break;
            case 6:
                q6 = (Payload *)(script + off);
                s = rsin(q6->yaw << 4);
                sv.vx = s * rcos(q6->pitch << 4) / 4096;
                sv.vy = rsin(q6->pitch << 4);
                sv.vz = -rcos(q6->yaw << 4) * rcos(q6->pitch << 4) / 4096;
                Gadget_SpawnHitSpheres_8007C4C8(&sv, q6->radius * 8, q6->unk8, q6->flags);
                break;
            }
        }

        switch (p[2]) {
        case 2:
        case 6:
            p += 16;
            off += 16;
            break;
        case 3:
        case 7:
            p += 8;
            off += 8;
            break;
        default:
            p += 4;
            off += 4;
            break;
        }

        goto loop;
    }
}
