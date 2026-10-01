#include "ctx.h"

typedef struct {
    u8 state;                           // 0 idle, 1 linear move, 2/3 turn (ArmStart Ent.state)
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
    u8 unk6[5];
} Blink;

typedef struct {
    u8 pad0[0x210];
    Swing swing[2];
    Blink blink[2];
} Obj;

extern s32 func_8010D960(s32);
extern s32 func_8010D890(s32);

void Banana_DancerArmRotate_80104DD4(Obj *o, s32 i) {
    s16 a;

    if (--o->swing[i].count <= 0) {
        o->swing[i].state = 0;
        o->blink[i].state = 1;
        o->blink[i].timer = 0;
        o->blink[i].cnt = 2;
        o->swing[i].cur = o->swing[i].dst;
        o->swing[i].ang = o->swing[i].ang0;
    } else {
        a = o->swing[i].ang + o->swing[i].step;
        if (o->swing[i].step >= 0) {
            if (a >= 0x800) {
                a -= 0x1000;
            } else if (a < -0x800) {
                a += 0x1000;
            }
        }
        o->swing[i].ang = a;
    }
    o->swing[i].posY = func_8010D960(o->swing[i].ang) * 91 / 4096;
    o->swing[i].posX = func_8010D890(o->swing[i].ang) * 91 / 4096;
}
