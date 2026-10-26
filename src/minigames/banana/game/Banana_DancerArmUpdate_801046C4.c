#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void Banana_DancerArmMove_80104F30(BananaDancer *, s32);
extern void Banana_DancerArmRotate_80104DD4(BananaDancer *, s32);
extern s32 rand(void);

void Banana_DancerArmUpdate_801046C4(BananaDancer *o, s32 i) {
    s32 tbl[2] = {4, 5};
    s32 st;

    st = o->arm[i].state;
    if (st == 1) {
        Banana_DancerArmMove_80104F30(o, i);
    } else if (st >= 2) {
        if (st < 4) {
            Banana_DancerArmRotate_80104DD4(o, i);
        }
    }

    if (o->input[i].state == 1) {
        if (o->input[i].cnt < 0) {
            o->input[i].state = 0;
            o->input[i].jx = 0;
            o->input[i].jy = 0;
            (o->prims[0] + *(tbl + i))->u0 = 0;
            (o->prims[0] + *(tbl + i))->v0 = 100;
            (o->prims[0] + *(tbl + i))->u1 = 30;
            (o->prims[0] + *(tbl + i))->v1 = 100;
            (o->prims[0] + *(tbl + i))->u2 = 0;
            (o->prims[0] + *(tbl + i))->v2 = 130;
            (o->prims[0] + *(tbl + i))->u3 = 30;
            (o->prims[0] + *(tbl + i))->v3 = 130;
            (o->prims[1] + *(tbl + i))->u0 = 0;
            (o->prims[1] + *(tbl + i))->v0 = 100;
            (o->prims[1] + *(tbl + i))->u1 = 30;
            (o->prims[1] + *(tbl + i))->v1 = 100;
            (o->prims[1] + *(tbl + i))->u2 = 0;
            (o->prims[1] + *(tbl + i))->v2 = 130;
            (o->prims[1] + *(tbl + i))->u3 = 30;
            (o->prims[1] + *(tbl + i))->v3 = 130;
        } else if (--o->input[i].timer < 0) {
            o->input[i].timer = 4;
            o->input[i].cnt--;
            o->input[i].jx = (rand() - 0x3FFF) % 2;
            o->input[i].jy = (rand() - 0x3FFF) % 2;

            if (o->input[i].cnt & 1) {
                (o->prims[0] + *(tbl + i))->u0 = 0;
                (o->prims[0] + *(tbl + i))->v0 = 100;
                (o->prims[0] + *(tbl + i))->u1 = 30;
                (o->prims[0] + *(tbl + i))->v1 = 100;
                (o->prims[0] + *(tbl + i))->u2 = 0;
                (o->prims[0] + *(tbl + i))->v2 = 130;
                (o->prims[0] + *(tbl + i))->u3 = 30;
                (o->prims[0] + *(tbl + i))->v3 = 130;
                (o->prims[1] + *(tbl + i))->u0 = 0;
                (o->prims[1] + *(tbl + i))->v0 = 100;
                (o->prims[1] + *(tbl + i))->u1 = 30;
                (o->prims[1] + *(tbl + i))->v1 = 100;
                (o->prims[1] + *(tbl + i))->u2 = 0;
                (o->prims[1] + *(tbl + i))->v2 = 130;
                (o->prims[1] + *(tbl + i))->u3 = 30;
                (o->prims[1] + *(tbl + i))->v3 = 130;
            } else {
                (o->prims[0] + *(tbl + i))->u0 = 30;
                (o->prims[0] + *(tbl + i))->v0 = 100;
                (o->prims[0] + *(tbl + i))->u1 = 0;
                (o->prims[0] + *(tbl + i))->v1 = 100;
                (o->prims[0] + *(tbl + i))->u2 = 30;
                (o->prims[0] + *(tbl + i))->v2 = 130;
                (o->prims[0] + *(tbl + i))->u3 = 0;
                (o->prims[0] + *(tbl + i))->v3 = 130;
                (o->prims[1] + *(tbl + i))->u0 = 30;
                (o->prims[1] + *(tbl + i))->v0 = 100;
                (o->prims[1] + *(tbl + i))->u1 = 0;
                (o->prims[1] + *(tbl + i))->v1 = 100;
                (o->prims[1] + *(tbl + i))->u2 = 30;
                (o->prims[1] + *(tbl + i))->v2 = 130;
                (o->prims[1] + *(tbl + i))->u3 = 0;
                (o->prims[1] + *(tbl + i))->v3 = 130;
            }
        }
    }

    o->off[*(tbl + i)].x = o->arm[i].posX / 4 + o->input[i].jx;
    o->off[*(tbl + i)].y = o->arm[i].posY / 4 + o->input[i].jy;
}
