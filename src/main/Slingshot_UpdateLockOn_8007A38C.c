#include "ctx.h"
#include "player.h"

typedef struct Unk8007A38C {
    void *unk0;
    s16 unk4;
    s16 unk6;
} Unk8007A38C;

extern u8 D_800E69D6_camSlingshotAim;
extern Player D_800EC2A0_player;
extern u8 D_800EC2C4_playerPosX[];
extern u8 D_800E7980_viewMatrix[];
extern Unk8007A38C D_800F5150_slingLockOns[];

extern void Camera_GetCurrentAt_8004B56C(SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Target_FindAlongDir_8007CE5C(void *, SVECTOR *, s32);
extern void Slingshot_AddLockOn_8007A4EC(s32);
extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern void func_80031350(void *, void *, void *, void *);
extern void Slingshot_DrawLockOnRing_80085ED8(s32, s32, s32);

void Slingshot_UpdateLockOn_8007A38C(void) {
    SVECTOR sp10;
    s32 sp18;
    s32 sp1C;
    s32 i;
    s32 temp;

    if (D_800E69D6_camSlingshotAim == 1) {
        Camera_GetCurrentAt_8004B56C(&sp10);
        sp10.vx -= D_800EC2A0_player.posX;
        sp10.vy -= D_800EC2A0_player.posY;
        sp10.vz -= D_800EC2A0_player.posZ;
        func_80030200(&sp10, &sp10);
    } else {
        sp10 = D_800EC2A0_player.dir;
    }
    temp = Target_FindAlongDir_8007CE5C(D_800EC2C4_playerPosX, &sp10, 0x190);
    if (temp != 0) {
        Slingshot_AddLockOn_8007A4EC(temp);
    }
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    for (i = 0; i < 3; i++) {
        if (D_800F5150_slingLockOns[i].unk0 != 0) {
            if (D_800F5150_slingLockOns[i].unk4 > 0) {
                D_800F5150_slingLockOns[i].unk4--;
            }
            func_80031350(D_800F5150_slingLockOns[i].unk0, &sp18, &sp1C, &sp1C);
            Slingshot_DrawLockOnRing_80085ED8(sp18 & 0xFFFF, sp18 >> 16, D_800F5150_slingLockOns[i].unk4);
        }
    }
}
