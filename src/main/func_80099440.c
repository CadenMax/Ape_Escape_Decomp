#include "ctx.h"

typedef struct Unk8 {
    u8 unk0[8];
} Unk8;

typedef struct Struct5AE0 {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u8 pad3C[0x8];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ u8 pad48[0x8];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 pad54[0xC];
    /* 0x60 */ Unk8 unk60;
    /* 0x68 */ Unk8 unk68;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ u8 pad74[0x4];
    /* 0x78 */ s16 unk78;
} Struct5AE0;

extern Struct5AE0 D_800F5AE0_rcCar;
extern Struct5AE0 D_800EC2A0_player;

extern s32 func_8007CAA8(s32);
extern void func_8009954C(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void func_80099440(s32 arg0, s32 arg1, s32 arg2) {
    Struct5AE0 *p;

    if (func_8007CAA8(7) != 0) {
        p = &D_800F5AE0_rcCar;
        if (p->unk70 != 0) {
            if (p->unk78 > 0) {
                return;
            }
            func_8009954C();
        }
        p->unk70 = 1;
        p->unk24 = arg0;
        p->unk2C = arg2;
        p->unk28 = arg1;
        p->unk30 = 0;
        p->unk34 = 0;
        p->unk38 = 0;
        p->unk60 = D_800EC2A0_player.unk60;
        p->unk68 = D_800EC2A0_player.unk68;
        p->unk44 = 0x40;
        p->unk46 = 0x40;
        p->unk50 = 0;
        Collision_Set_80071EA4(2, &p->unk24, p);
        p->unk78 = 0xA;
    }
}
