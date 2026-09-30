#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct16;

typedef struct {
    u16 unk0;
    u16 unk2;
} AnimSeq;

typedef struct {
    u8 pad0[0x24];
    VECTOR pos;
    u8 pad34[0x5C - 0x34];
    u16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    AnimSeq *unk70;
    u8 pad74[4];
    u8 unk78;
    u8 pad79;
    s16 unk7A;
} Obj;

extern Struct16 D_80141384;
extern Obj D_801421C0_wreck;

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void SpecterLand_DrawModel_8013D63C(Obj *, Struct16 *, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void SpecterLand_BossWreckUpdate_8013ECD4(void) {
    Struct16 sp10;
    SVECTOR sp20;
    SVECTOR sp28;
    s32 angle;
    u16 frame;

    sp10 = D_80141384;
    if (D_801421C0_wreck.unk78 != 0) {
        frame = D_801421C0_wreck.unk5C + 1;
        D_801421C0_wreck.unk5C = frame;
        if (D_801421C0_wreck.unk70->unk2 < frame) {
            D_801421C0_wreck.unk5C = D_801421C0_wreck.unk70->unk0;
        }
        angle = (D_801421C0_wreck.unk78 << 9) % 4096;
        D_801421C0_wreck.unk60 = func_8002FC40(angle);
        D_801421C0_wreck.unk62 = 0;
        D_801421C0_wreck.unk64 = func_8002FB70(angle);
        SpecterLand_DrawModel_8013D63C(&D_801421C0_wreck, &sp10, 0);
        func_800A3820(&sp28, 0, 8);
        sp28.vx = D_801421C0_wreck.pos.vx;
        sp28.vy = D_801421C0_wreck.pos.vy - 0x40;
        sp28.vz = D_801421C0_wreck.pos.vz;
        sp20 = sp28;
        Effect_Spawn_80069918(5, &sp20);
        Effect_Spawn_80069918(5, &sp20);
        Effect_Spawn_80069918(0x28, &sp20);
        Effect_Spawn_80069918(0x30, &sp20);
        D_801421C0_wreck.pos.vy += D_801421C0_wreck.unk7A;
        D_801421C0_wreck.unk7A += 2;
        D_801421C0_wreck.unk78--;
    }
}
