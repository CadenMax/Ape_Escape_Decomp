#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
void Monkey_SetDir8_80036BF0(s16 arg0) {
    Monkey *p = D_800B4DC8_curMonkey;
    p->dir.vx = 0;
    p->dir.vy = 0;
    p->dir.vz = 0;
    switch (arg0) {
    case 0:
    default:
        p->dir.vz = -0x1000;
        break;
    case 1:
        p->dir.vx = -0xB50;
        p->dir.vz = -0xB50;
        break;
    case 2:
        p->dir.vx = -0x1000;
        break;
    case 3:
        p->dir.vx = -0xB50;
        p->dir.vz = 0xB50;
        break;
    case 4:
        p->dir.vz = 0x1000;
        break;
    case 5:
        p->dir.vx = 0xB50;
        p->dir.vz = 0xB50;
        break;
    case 6:
        p->dir.vx = 0x1000;
        break;
    case 7:
        p->dir.vx = 0xB50;
        p->dir.vz = -0xB50;
        break;
    }
}
