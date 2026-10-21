#include "ctx.h"

typedef struct {
    u8 state;                           // 0 idle, 1 linear move, 2 turn (ArmStart Ent.state; 3 is also dispatched to ArmRotate but nothing sets it)
    u8 cur;                             // current pose index (ArmStart Ent.cur)
    u8 dst;                             // target pose index (ArmStart Ent.dst)
    u8 posX;                            // pom-pom offset X x4, output of the move
    u8 posY;                            // pom-pom offset Y x4, output of the move
    u8 unk5;
    s16 ang0;
    s16 ang;
    s16 step;
    s8 count;
    u8 padD;
} Swing;

typedef struct {
    u8 prev;                            // state before the shake (ArmInput Ent1.prev)
    u8 state;                           // arm input state, 1 = shake (Ent1.state)
    u8 dir;                             // stick direction 1-8 (Ent1.dir)
    u8 dir2;                            // direction when the state was entered (Ent1.dir2)
    u8 cnt;                             // shake flips left (Ent1.cnt)
    u8 timer;                           // frames to the next flip (Ent1.timer)
    u8 jitter[5];                       // [0] jx, [1] jy random +-1 shake offsets (Ent1.jx/jy), then x, y, flag
} Blink;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Ft4;

typedef struct {
    s16 x;
    s16 y;
} Pos;

typedef struct {
    Ft4 a[6];
    Ft4 b[6];
    u8 pad1E0[0x1F8 - 0x1E0];
    Pos pos[6];
    Swing swing[2];
    Blink blink[2];
} Obj;

extern void Banana_DancerArmMove_80104F30(Obj *, s32);
extern void Banana_DancerArmRotate_80104DD4(Obj *, s32);
extern s32 rand(void);

void Banana_DancerArmUpdate_801046C4(Obj *o, s32 i) {
    s32 tbl[2] = {4, 5};
    s32 st;

    st = o->swing[i].state;
    if (st == 1) {
        Banana_DancerArmMove_80104F30(o, i);
    } else if (st >= 2) {
        if (st < 4) {
            Banana_DancerArmRotate_80104DD4(o, i);
        }
    }

    if (o->blink[i].state == 1) {
        if ((s8)o->blink[i].cnt < 0) {
            o->blink[i].state = 0;
            o->blink[i].jitter[0] = 0;
            o->blink[i].jitter[1] = 0;
            (o->a + *(tbl + i))->u0 = 0;
            (o->a + *(tbl + i))->v0 = 100;
            (o->a + *(tbl + i))->u1 = 30;
            (o->a + *(tbl + i))->v1 = 100;
            (o->a + *(tbl + i))->u2 = 0;
            (o->a + *(tbl + i))->v2 = 130;
            (o->a + *(tbl + i))->u3 = 30;
            (o->a + *(tbl + i))->v3 = 130;
            (o->b + *(tbl + i))->u0 = 0;
            (o->b + *(tbl + i))->v0 = 100;
            (o->b + *(tbl + i))->u1 = 30;
            (o->b + *(tbl + i))->v1 = 100;
            (o->b + *(tbl + i))->u2 = 0;
            (o->b + *(tbl + i))->v2 = 130;
            (o->b + *(tbl + i))->u3 = 30;
            (o->b + *(tbl + i))->v3 = 130;
        } else if ((s8)--o->blink[i].timer < 0) {
            o->blink[i].timer = 4;
            o->blink[i].cnt--;
            o->blink[i].jitter[0] = (rand() - 0x3FFF) % 2;
            o->blink[i].jitter[1] = (rand() - 0x3FFF) % 2;

            if (o->blink[i].cnt & 1) {
                (o->a + *(tbl + i))->u0 = 0;
                (o->a + *(tbl + i))->v0 = 100;
                (o->a + *(tbl + i))->u1 = 30;
                (o->a + *(tbl + i))->v1 = 100;
                (o->a + *(tbl + i))->u2 = 0;
                (o->a + *(tbl + i))->v2 = 130;
                (o->a + *(tbl + i))->u3 = 30;
                (o->a + *(tbl + i))->v3 = 130;
                (o->b + *(tbl + i))->u0 = 0;
                (o->b + *(tbl + i))->v0 = 100;
                (o->b + *(tbl + i))->u1 = 30;
                (o->b + *(tbl + i))->v1 = 100;
                (o->b + *(tbl + i))->u2 = 0;
                (o->b + *(tbl + i))->v2 = 130;
                (o->b + *(tbl + i))->u3 = 30;
                (o->b + *(tbl + i))->v3 = 130;
            } else {
                (o->a + *(tbl + i))->u0 = 30;
                (o->a + *(tbl + i))->v0 = 100;
                (o->a + *(tbl + i))->u1 = 0;
                (o->a + *(tbl + i))->v1 = 100;
                (o->a + *(tbl + i))->u2 = 30;
                (o->a + *(tbl + i))->v2 = 130;
                (o->a + *(tbl + i))->u3 = 0;
                (o->a + *(tbl + i))->v3 = 130;
                (o->b + *(tbl + i))->u0 = 30;
                (o->b + *(tbl + i))->v0 = 100;
                (o->b + *(tbl + i))->u1 = 0;
                (o->b + *(tbl + i))->v1 = 100;
                (o->b + *(tbl + i))->u2 = 30;
                (o->b + *(tbl + i))->v2 = 130;
                (o->b + *(tbl + i))->u3 = 0;
                (o->b + *(tbl + i))->v3 = 130;
            }
        }
    }

    o->pos[*(tbl + i)].x = (s8)o->swing[i].posX / 4 + (s8)o->blink[i].jitter[0];
    o->pos[*(tbl + i)].y = (s8)o->swing[i].posY / 4 + (s8)o->blink[i].jitter[1];
}
