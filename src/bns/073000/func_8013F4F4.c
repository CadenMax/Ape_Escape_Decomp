#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern s32 D_800EC2C8;

extern void func_8013F3D0(Zako *);
extern void func_80058154(Zako *, s16);
extern void func_8013F184(Zako *);
extern void func_8013E260(Zako *);
extern void func_8013E824(Zako *);
extern s32 func_8013E848(Zako *);
extern void func_8013F264(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void func_8013DD24(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_8006B450(s16, s16, s16);
extern void func_8013E010(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void func_8013DCD4(Zako *);
extern void func_8013E980(Zako *);
extern s32 func_8013EABC(Zako *);
extern void func_8013E99C(Zako *);
extern void func_8013EAF4(Zako *);
extern void func_8013E580(Zako *);
extern void func_8013E220(Zako *);
extern void func_8013E3B4(Zako *);
extern void func_8013EBD4(Zako *);
extern void func_8013EB58(Zako *);
extern void func_8013E6F4(Zako *);
extern void func_8013EC88(Zako *);
extern void func_8013EE4C(Zako *);

void func_8013F4F4(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        func_8013F3D0(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013F184(arg0);
    if (arg0->kbMode != 0) {
        func_8013E260(arg0);
        func_8013E824(arg0);
        return;
    }
    if (func_8013E848(arg0) != 0) {
        return;
    }
    switch (arg0->state) {
    case 12:
        if (((Entry *)arg0->animTable)[arg0->anim].unk0 + 2 < arg0->animFrame) {
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        func_8013F264(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 13;
            Zako_DisableCollision_80051E54(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
            func_8013DD24(arg0);
            arg0->size = 0;
            Zako_DropItems_8005218C(arg0);
            Obj_PlaySE_80055424(arg0, 0x4D);
            func_8006B450(arg0->posX, arg0->posY, arg0->posZ);
        }
        break;
    case 13:
        func_8013E010(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            Zako_Kill_80051EB8(arg0, 1);
        }
        break;
    case 8:
        if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->unkA4) != 0) {
            if (((arg0->homeY - D_800EC2C8) < 0 ? -(arg0->homeY - D_800EC2C8) : (arg0->homeY - D_800EC2C8)) < 200) {
                arg0->state = 9;
                arg0->anim = 10;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                arg0->size = 12;
                arg0->velY = 0;
                Zako_EnableCollision_80051DEC(arg0);
            }
        }
        break;
    case 9:
        Zako_TurnToPlayer_8005698C(arg0);
        arg0->velY += 7;
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk0 + 0x28);
        if (Zako_FallToGround_800564AC(arg0) != 0) {
            arg0->state = 10;
            Obj_PlaySE_80055424(arg0, 0x4B);
            Obj_PlaySE_80055424(arg0, 0x8D);
            func_8013DCD4(arg0);
        }
        break;
    case 10:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            func_8013E980(arg0);
        }
        break;
    case 1:
        if (func_8013EABC(arg0) == 0) {
            arg0->state = 11;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        } else {
            Zako_TurnToPlayer_8005698C(arg0);
            func_8013E99C(arg0);
        }
        break;
    case 11:
        func_8013EAF4(arg0);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 0x12) {
            arg0->state = 6;
            Obj_Countdown_800558AC(arg0, 5);
            Obj_PlaySE_80055424(arg0, 0x8E);
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(arg0);
        func_8013E580(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 7;
            Obj_Countdown_800558AC(arg0, 0x22);
            func_8013E220(arg0);
            func_8013E3B4(arg0);
        }
        break;
    case 7:
        func_8013E580(arg0);
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E980(arg0);
            func_8013E260(arg0);
        }
        break;
    case 2:
        func_8013E580(arg0);
        func_8013EBD4(arg0);
        if (arg0->anim != 2) {
            arg0->animFrame++;
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            func_8013EB58(arg0);
        }
        break;
    case 3:
        arg0->animFrame++;
        func_8013E6F4(arg0);
        func_8013E580(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            func_8013E260(arg0);
            func_8013E980(arg0);
            func_8013E260(arg0);
        }
        break;
    case 4:
        func_8013EC88(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            func_8013EE4C(arg0);
        }
        break;
    }
}
