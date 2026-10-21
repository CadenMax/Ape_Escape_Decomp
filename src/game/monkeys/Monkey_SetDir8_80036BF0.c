#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
void Monkey_SetDir8_80036BF0(s16 dir8) {
    Monkey *m = D_800B4DC8_curMonkey;
    m->dir.vx = 0;
    m->dir.vy = 0;
    m->dir.vz = 0;

    switch (dir8) {
    case 0:
    default:
        m->dir.vz = -0x1000;
        break;
    case 1:
        m->dir.vx = -0xB50;
        m->dir.vz = -0xB50;
        break;
    case 2:
        m->dir.vx = -0x1000;
        break;
    case 3:
        m->dir.vx = -0xB50;
        m->dir.vz = 0xB50;
        break;
    case 4:
        m->dir.vz = 0x1000;
        break;
    case 5:
        m->dir.vx = 0xB50;
        m->dir.vz = 0xB50;
        break;
    case 6:
        m->dir.vx = 0x1000;
        break;
    case 7:
        m->dir.vx = 0xB50;
        m->dir.vz = -0xB50;
        break;
    }
}
