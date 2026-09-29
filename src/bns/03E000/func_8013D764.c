#include "ctx.h"

typedef struct AnimFrame {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimFrame;

typedef struct Unk90 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
} Unk90;

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u8 pad26[0x6];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 pad2E[0x2E];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 pad5E[0x21];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ s8 unk80;
    /* 0x81 */ u8 pad81[0x7];
    /* 0x88 */ u32 unk88;
    /* 0x8C */ u8 pad8C[0x4];
    /* 0x90 */ Unk90 *unk90;
    /* 0x94 */ u8 pad94[0x1C];
    /* 0xB0 */ s16 unkB0;
} Entity;

extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Entity *, s32, s32, s32, s32);
extern void func_8013D738(Entity *);

void func_8013D764(Entity *arg0) {
    Unk90 *temp;
    u16 frame;
    AnimFrame *anim;

    temp = arg0->unk90;
    if (func_80055738(arg0, temp->unk0, temp->unk2, temp->unk4, 0xC) != 0) {
        temp = arg0->unk90;
        Obj_TurnToward_8005687C(arg0, (s16)(temp->unk8 - arg0->unk24), (s16)(temp->unkC - arg0->unk2C), 0, arg0->unkB0);
        arg0->unk80 = 5;
    }
    func_8013D738(arg0);
    frame = arg0->unk5C + 1;
    anim = (AnimFrame *)(arg0->unk7F * 4 + arg0->unk88);
    arg0->unk5C = frame;
    if (anim->unk2 < frame) {
        arg0->unk5C = anim->unk0;
    }
}
