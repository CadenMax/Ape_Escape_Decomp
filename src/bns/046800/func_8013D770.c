#include "ctx.h"

typedef struct AnimFrame {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} AnimFrame;

typedef struct Entity {
    u8 pad0[0x8C];
    u16 unk8C;
    u8 unk8E;
    u8 unk8F;
    AnimFrame *unk90;
    u8 pad94[0x9A - 0x94];
    u16 unk9A;
    u8 pad9C[0x9E - 0x9C];
    u16 unk9E;
    u8 padA0[0xA6 - 0xA0];
    s16 unkA6;
    u8 padA8[0xAC - 0xA8];
    s16 unkAC;
    u8 padAE[0xBC - 0xAE];
    s16 unkBC;
    u8 padBE[0xC0 - 0xBE];
    s16 unkC0;
} Entity;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_8013D770(Entity *e) {
    AnimFrame *frame;
    s32 angle;

    if (e->unk8C != 0) {
        e->unk8E ^= 1;
        frame = e->unk90 + e->unk8E;
        e->unkBC = frame->unk0;
        e->unkC0 = frame->unk4;
        return;
    }

    angle = (e->unkAC + 0x100) % 0x1000;
    e->unkBC = e->unk9A + ((func_8002FC40(angle) * e->unkA6) >> 12);
    e->unkC0 = e->unk9E + ((func_8002FB70(angle) * e->unkA6) >> 12);
}
