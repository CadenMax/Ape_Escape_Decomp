#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0;
extern s32 D_80145D20;
extern s32 D_80145D24;
extern s32 D_80145D28;
extern s32 D_80145D38;
extern u8 D_800B1DB0[];

extern void func_80140A18(Zako *);
extern void func_80058154(Zako *, s16);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void func_801402D8(Zako *);
extern void func_801401F8(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void func_80140EE0(Zako *);
extern void func_80140B40(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void func_80140C54(Zako *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80140088(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 func_80140358(Zako *);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern void func_801409AC(Zako *, s32);
extern void func_8014095C(Zako *, s32, s32);
extern s32 func_80140244(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_8013D54C(s32, s32, s32, s32, s32);
extern void func_80140554(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void func_801403FC(Zako *);
extern void func_8014006C(Zako *);
extern void func_801403C0(Zako *);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern void func_80140F5C();
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void func_80140778(Zako *);

void func_80140F84(Zako *arg0) {
    Vec3s v;
    s32 i;
    s32 t;
    s32 p;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        func_80140A18(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->kbMode != 0) {
        if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
            arg0->velZ = 0;
            arg0->velX = 0;
        }
        return;
    }
    func_801402D8(arg0);
    func_801401F8(arg0);
    switch (arg0->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk2);
        func_80140EE0(arg0);
        break;
    case 11:
        func_80140B40(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 10;
            arg0->anim = 6;
            arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->size = 0xFF;
            arg0->flags.w |= 0x4000000;
            func_80140C54(arg0);
            D_80145D20 = 0;
            Sound_PlaySE_800878D0(8);
        }
        break;
    case 10:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk0);
        func_80140C54(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80140088(arg0, 1);
            arg0->size = 15;
            arg0->flags.w &= ~0x4000000;
            Zako_EnableCollision_80051DEC(arg0);
            Sound_PlaySE_800878D0(0xC);
        }
        break;
    case 2:
        Zako_MoveTowardPlayer_800555F8(arg0, func_80140358(arg0));
        func_801409AC(arg0, D_80145D24);
        func_8014095C(arg0, 0x17, 0x39);
        if (D_80145D24 != 0) {
            func_8014095C(arg0, 0x16, 0x38);
            arg0->animFrame++;
            if (((Entry *) arg0->animTable)[arg0->anim].unk2 < arg0->animFrame) {
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
            }
            t = D_80145D24;
            if (t == 1) {
                arg0->state = 5;
                arg0->anim = 2;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                D_80145D38 = t;
                Sound_PlaySE_800878D0(9);
            }
        } else if (arg0->countdown == 0 || --arg0->countdown == 0) {
            func_80140088(arg0, arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk2);
        }
        func_80140244(arg0);
        break;
    case 5:
        if (arg0->countdown != 0) {
            arg0->countdown--;
        }
        if (arg0->animFrame < ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_TurnToPlayer_8005698C(arg0);
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            if (((D_800AE9D0 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
                if (arg0->animFrame < ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x18) {
                    p = arg0->unk74;
                    func_8013D54C(2, arg0->slot, p, p, 0);
                }
            }
            func_80140554(arg0);
        } else if (arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_LoadModel_80052058(arg0, 0x1E);
        }
        func_801403FC(arg0);
        if (func_80140244(arg0) == 0) {
            func_8014095C(arg0, 0x3B, 0x62);
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                func_8014006C(arg0);
            }
        }
        break;
    case 7:
        if (arg0->anim == 0) {
            Zako_MoveTowardPlayer_800555F8(arg0, func_80140358(arg0));
            func_801409AC(arg0, 0);
            func_8014095C(arg0, 0x17, 0x39);
        }
        if (D_80145D28 != 0 || func_80140244(arg0) == 0) {
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                if (arg0->anim == 0) {
                    arg0->anim = 6;
                    arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                } else {
                    arg0->state = 3;
                    arg0->anim = 7;
                    arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                    Obj_Countdown_800558AC(arg0, 0x3C);
                    D_80145D28 = 0;
                }
            }
        }
        break;
    case 3:
        func_801403C0(arg0);
        D_80145D24 = 0xF0;
        D_80145D20 = 1;
        if (arg0->anim == 9) {
            Zako_MoveTowardPlayer_800555F8(arg0, 0x14);
            func_801409AC(arg0, 0);
            arg0->animFrame++;
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk2;
                func_8014095C(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk2 - ((Entry *) arg0->animTable)[arg0->anim].unk0, 0);
            }
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 7:
                arg0->anim = 8;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                break;
            case 8:
                arg0->anim = 9;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                break;
            case 9:
                func_8014006C(arg0);
                Obj_Countdown_800558AC(arg0, 0x78);
                D_80145D20 = 0;
                break;
            }
        }
        break;
    case 8:
        func_80140244(arg0);
        if (D_80145D24 != 0) {
            D_80145D24 = 0x1F;
        }
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            func_8014006C(arg0);
            Obj_Countdown_800558AC(arg0, 0x78);
            D_80145D20 = 0;
            if (D_80145D24 != 0) {
                D_80145D24 = 0;
                Zako_LoadModel_80052058(arg0, 0x1E);
            }
        }
        break;
    case 9:
        arg0->animFrame++;
        func_8014095C(arg0, 0x12, 1);
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            func_80140088(arg0, 1);
        }
        break;
    case 4:
        if (arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_ShakeCamera_800553EC(arg0, 2);
            Sound_PlaySE_800878D0(0x79);
            for (i = 0; i < 36; i++) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.x = arg0->posX + (((D_800AE9D0 >> 8) - 0x80) * 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.y = arg0->posY - (D_800AE9D0 >> 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.z = arg0->posZ + (((D_800AE9D0 >> 8) - 0x80) * 8);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->posX;
            v.y = arg0->posY - 0x20;
            v.z = arg0->posZ;
            func_800702E4(&v, D_800B1DB0, 1, 0, 0);
        }
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            func_80140F5C();
            Zako_Kill_80051EB8(arg0, 1);
        }
        break;
    }
    func_80140778(arg0);
}
