#include "ctx.h"
typedef struct { char pad[0x24]; u16 x, px, y, py, z; char tail[6]; s32 height; } Player;
typedef struct { u16 x,y,z,pad,x2,y2,z2,pad2,x3,y3,z3; } Scratch;
extern Player D_800EC2A0_player;
extern void func_80047578(s32,s32,s32,s32);
extern void func_80047484(s32,s32,s32,s32);
void func_8013D000(s32 actor) {
    Scratch* s = (Scratch*)0x1F800000;
    s32 height;
    s->x3 = D_800EC2A0_player.x;
    s->y3 = D_800EC2A0_player.y;
    s->z3 = D_800EC2A0_player.z;
    height = D_800EC2A0_player.height;
    s->x2 = s->x3 - 0x100;
    s->y2 = s->y3 - (height + 0x60);
    s->z2 = s->z3;
    s->x = s->x3 + 0x100;
    s->y = s->y3 - (height * 4 + 0x60);
    s->z = s->z3;
    func_80047578(actor,3,3,3);
    func_80047484(actor,3,3,3);
}
