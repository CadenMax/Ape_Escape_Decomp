#include "ctx.h"
#include "player.h"

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Cam {
    u8 pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Cam;

typedef struct Game4410 {
    u8 pad0[0x15A];
    u16 unk15A;
} Game4410;

typedef struct AnimEntry {
    u16 unk0;
    u16 pad2;
    s32 pad4;
} AnimEntry;

typedef struct Payload {
    signed char x;
    signed char y;
    signed char z;
    signed char unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    u16 unk8;
    u16 unkA;
} Payload;

extern Player D_800EC2A0_player;
extern Game4410 D_800F4410_gameHi;
extern Cam D_800F51E0_gadgets;
extern MATRIX D_800F47F0_poseMats;
extern s32 (*D_800B035C_playerScriptCallbacks[])(void);
extern void (*D_800B048C_playerActions[])(void);

extern void Sound_PlaySE_800878D0(s32);
extern void Player_PlaySE_800689CC(s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void func_800300D0(MATRIX *, void *, void *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Gadget_SpawnHitSpheres_8007C4C8(void *, s32, s32, s32);

// Per-state script interpreter for Spike: its opcodes include 4 (call from
// D_800B035C_playerScriptCallbacks) and 5 (run a player action from D_800B048C_playerActions).
void Player_RunStateScript_800644B4(AnimEntry *tbl, u8 *script) {
    SVECTOR sv;
    Player *pl;
    Game4410 *g;
    Cam *cam;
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
    /* Keep the address addition wide: GCC 2.8.1 then rematerializes the
     * high half and uses addiu for D_800F47F0_poseMats in case 3. */
    matrixBase = 0x800F0000LL;
    p = script;
    off = 4;
loop:
    if (p[0] != 0xFF) {
        id = p[0];
        if (id == pl->state && p[1] + tbl[id % 128].unk0 == pl->animFrame && pl->animFrac == 0) {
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
                    func_800300D0(m, &sv, &sv);
                    o->unk0 = pl->posX + sv.vx;
                    o->unk4 = pl->posY + sv.vy;
                    o->unk8 = pl->posZ + sv.vz;
                    o->unk20 = q->unk3 * 8;
                    s = func_8002FB70(q->unk4 << 4);
                    sv.vx = s * func_8002FC40(q->unk5 << 4) / 4096;
                    sv.vy = func_8002FB70(q->unk5 << 4);
                    sv.vz = -func_8002FC40(q->unk4 << 4) * func_8002FC40(q->unk5 << 4) / 4096;
                    func_800300D0(m, &sv, &o->unk18);
                    o->unk24 = q->unk8;
                    o->unk26 = q->unkA;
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
                        func_800300D0(m3, &sv, &sv);
                        o3->unk0 = pl->posX + sv.vx;
                        o3->unk4 = pl->posY + sv.vy;
                        o3->unk8 = pl->posZ + sv.vz;
                        o3->unk20 = q3->unk3 * 8;
                        Collision_Set_80071EA4(8, o3, pl);
                        o3->unk24 = 0x100;
                        o3->unk26 = 0;
                    }
                }
                break;
            case 7:
                if (g->unk15A != 0xB && pl->cookies > 0) {
                    o7 = Collision_AllocShape_80072280();
                    if (o7 != 0) {
                        o7->unk18 = pl->dir;
                        o7->unk0 = cam->unk60;
                        o7->unk4 = cam->unk62;
                        o7->unk8 = cam->unk64;
                        o7->unk20 = ((Payload *)(script + off))->unk3 * 8;
                        Collision_Set_80071EA4(8, o7, pl);
                        o7->unk24 = 0x100;
                        o7->unk26 = 0;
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
                s = func_8002FB70(q6->unk4 << 4);
                sv.vx = s * func_8002FC40(q6->unk5 << 4) / 4096;
                sv.vy = func_8002FB70(q6->unk5 << 4);
                sv.vz = -func_8002FC40(q6->unk4 << 4) * func_8002FC40(q6->unk5 << 4) / 4096;
                Gadget_SpawnHitSpheres_8007C4C8(&sv, q6->unk3 * 8, q6->unk8, q6->unkA);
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
