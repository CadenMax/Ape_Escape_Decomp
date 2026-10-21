#include "ctx.h"

typedef struct {
    u8 pad0[0x2C];
    u32 contact;                        // CollisionShape.contact: kind << 28 | node; 6 = this beam's own hit sphere touched a body
} Ent;

typedef struct {
    Ent *shape;                         // this frame's collision shape (0 = none)
    SVECTOR a;
    SVECTOR b;
    void *owner;                        // object that fired it
    u8 state;
    u8 pad19;
    s8 width;                           // ribbon width (Effect_DrawStrip k)
    u8 pad1B;
    u16 timer;
    u16 elapsed;                        // frames since the beam fired: 0 on entering state 2, +1 per frame, 16 ends the flight; copied to timer for state 3
    SVECTOR *src;
    s16 vel[3];
    u8 pad2A[2];
    s32 se;                             // SE id played when it fires
} Beam;

extern Beam D_8013FB90_beams[];
extern u8 D_800B1D08_ringTemplate1[];
extern u8 D_8013F990_beamTexture[];

extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Obj_PlaySE_80055424(void *, s32);
extern s16 Ground_GetHeight_80043420(s32, s32, s32);
extern void ZakoAI_Type6C_BeamHitSphere_8013DB34(Beam *, void *, s32, s32);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);

void ZakoAI_Type6C_UpdateBeams_8013DCC8(void) {
    SVECTOR pts[16];
    Beam *e;
    s32 i;
    s32 k;
    s16 r;
    s32 d;
    SVECTOR *q;

    for (i = 3, e = D_8013FB90_beams; i >= 0; i--, e++) {
        if (e->state == 0) {
            continue;
        }

        switch (e->state) {
        case 1:
            e->b = *e->src;
            e->a = e->b;
            Effect_SpawnGlow_8006EDD8(&e->b, 3, 0x300, 0);
            e->state = 2;
            e->elapsed = 0;
            e->width = 0xC;
            Effect_Spawn_80069918(0x114, &e->b);
            Effect_SpawnRings_800702E4(&e->b, D_800B1D08_ringTemplate1, 1, 0, e->vel);
            Camera_Shake_80048A20(0);
            Obj_PlaySE_80055424(e->owner, e->se);
            break;
        case 2:
            e->elapsed++;

            if (e->width < 0x24) {
                e->width += 4;
            }

            e->a.vx += e->vel[0];
            e->a.vy += e->vel[1];
            e->a.vz += e->vel[2];
            r = Ground_GetHeight_80043420(e->a.vx, e->a.vy, e->a.vz);
            if (e->elapsed >= 16 || e->a.vy > r || (e->shape != 0 && (e->shape->contact >> 28) == 6)) {
                if (((e->a.vy - r) < 0 ? -(e->a.vy - r) : (e->a.vy - r)) < 0x100) {
                    e->a.vy = r - 0x20;
                }

                e->state = 3;
                e->timer = e->elapsed;
                Effect_Spawn_80069918(0x114, &e->a);
                Effect_SpawnRings_800702E4(&e->a, D_800B1D08_ringTemplate1, 1, 0, 0);
            } else {
                ZakoAI_Type6C_BeamHitSphere_8013DB34(e, e->owner, 0x80, 0x200);
            }
            break;
        case 3:
            e->b.vx += e->vel[0];
            e->b.vy += e->vel[1];
            e->b.vz += e->vel[2];
            e->width -= 8;
            if (e->width < 4) {
                e->width = 4;
            }

            if (--e->timer == 0) {
                e->state = 0;
            }
            break;
        }
    }

    for (i = 3, e = D_8013FB90_beams; i >= 0; i--, e++) {
        if (e->state >= 2) {
            q = pts;
            pts[0] = e->b;

            for (k = 16; k > 0; k--) {
                q->vx = (e->b.vx * k + e->a.vx * (16 - k)) / 16;
                q->vy = (e->b.vy * k + e->a.vy * (16 - k)) / 16;
                q->vz = (e->b.vz * k + e->a.vz * (16 - k)) / 16;
                q++;
            }

            Effect_DrawStrip_8006F430(pts, 16, D_8013F990_beamTexture, e->width);
            Effect_Spawn_80069918(0x2F, &e->a);
        }
    }
}
