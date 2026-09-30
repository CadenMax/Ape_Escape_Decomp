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
    SVECTOR aimDir;
    s32 sxy;
    s32 depth;
    s32 i;
    s32 target;

    if (D_800E69D6_camSlingshotAim == 1) {
        Camera_GetCurrentAt_8004B56C(&aimDir);
        aimDir.vx -= D_800EC2A0_player.posX;
        aimDir.vy -= D_800EC2A0_player.posY;
        aimDir.vz -= D_800EC2A0_player.posZ;
        func_80030200(&aimDir, &aimDir);
    } else {
        aimDir = D_800EC2A0_player.dir;
    }
    target = Target_FindAlongDir_8007CE5C(D_800EC2C4_playerPosX, &aimDir, 0x190);
    if (target != 0) {
        Slingshot_AddLockOn_8007A4EC(target);
    }
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    for (i = 0; i < 3; i++) {
        if (D_800F5150_slingLockOns[i].unk0 != 0) {
            if (D_800F5150_slingLockOns[i].unk4 > 0) {
                D_800F5150_slingLockOns[i].unk4--;
            }
            func_80031350(D_800F5150_slingLockOns[i].unk0, &sxy, &depth, &depth);
            Slingshot_DrawLockOnRing_80085ED8(sxy & 0xFFFF, sxy >> 16, D_800F5150_slingLockOns[i].unk4);
        }
    }
}
