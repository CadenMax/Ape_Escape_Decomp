#include "ctx.h"

typedef struct { s16 x, y, z, pad; } Vec3s16;

typedef struct Unk8007A38C {
    void *unk0;
    s16 unk4;
    s16 unk6;
} Unk8007A38C;

typedef struct Unk800EC2A0 {
    s32 unk00[9];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s32 unk30[12];
    Vec3s16 unk60;
} Unk800EC2A0;

extern u8 D_800E69D6;
extern Unk800EC2A0 D_800EC2A0_player;
extern u8 D_800EC2C4[];
extern u8 D_800E7980_viewMatrix[];
extern Unk8007A38C D_800F5150[];

extern void func_8004B56C(Vec3s16 *);
extern void func_80030200(Vec3s16 *, Vec3s16 *);
extern s32 func_8007CE5C(void *, Vec3s16 *, s32);
extern void func_8007A4EC(s32);
extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern void func_80031350(void *, void *, void *, void *);
extern void func_80085ED8(s32, s32, s32);

void func_8007A38C(void) {
    Vec3s16 sp10;
    s32 sp18;
    s32 sp1C;
    s32 i;
    s32 temp;

    if (D_800E69D6 == 1) {
        func_8004B56C(&sp10);
        sp10.x -= D_800EC2A0_player.unk24;
        sp10.y -= D_800EC2A0_player.unk28;
        sp10.z -= D_800EC2A0_player.unk2C;
        func_80030200(&sp10, &sp10);
    } else {
        sp10 = D_800EC2A0_player.unk60;
    }
    temp = func_8007CE5C(D_800EC2C4, &sp10, 0x190);
    if (temp != 0) {
        func_8007A4EC(temp);
    }
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    for (i = 0; i < 3; i++) {
        if (D_800F5150[i].unk0 != 0) {
            if (D_800F5150[i].unk4 > 0) {
                D_800F5150[i].unk4--;
            }
            func_80031350(D_800F5150[i].unk0, &sp18, &sp1C, &sp1C);
            func_80085ED8(sp18 & 0xFFFF, sp18 >> 16, D_800F5150[i].unk4);
        }
    }
}
