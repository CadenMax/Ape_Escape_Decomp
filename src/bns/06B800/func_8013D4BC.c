#include "ctx.h"
#include "zako.h"

typedef struct EntryA {
    s8 pad0[6];
    s16 unk6;
    s8 pad8[2];
    s16 unkA;
    s8 padC[0x38 - 0xC];
} EntryA;

typedef struct Glob {
    s8 pad0[0x8214];
    EntryA *unk8214;
} Glob;

extern Glob D_800EC410;
extern u8 D_800E78A2;

extern void func_80058658(Zako *, s32);
extern void func_8005868C(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s16 func_8013D2B8(Zako *, s32, s32);
extern s32 func_800585F0(Zako *, s32, s32, s32);
extern void func_8013D454(Zako *);
extern s32 func_8013D3FC(Zako *);
extern void func_8013D4A8(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void func_8013D3D0(Zako *);

void func_8013D4BC(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->unk4A = -0x4000;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 0;
        obj->unk44 = 0;
        obj->unk48 = 0;
        if (obj->pathLen != 0) {
            func_80058658(obj, 0);
            func_8005868C(obj, 1);
            obj->homeY = obj->posY -= 0x64;
        }
        obj->state = 1;
        obj->flags.w &= ~0x40;
        D_800EC410.unk8214[obj->unk70].unk6 = 0xFA;
        D_800EC410.unk8214[obj->unk70].unkA = 0xFA;
        obj->anim = 0;
        obj->animFrame = obj->animTable[0];
        obj->flags.w |= 8;
    }
    switch (obj->state) {
    case 1:
        if (D_800E78A2 == 1) {
            obj->state = 2;
            Obj_Countdown_800558AC(obj, 0x28);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (func_800585F0(obj, func_8013D2B8(obj, 0x34, 8), 0, 0) != 0 && obj->pathIdx == 3) {
                obj->state = 3;
                func_8013D454(obj);
            }
            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 3:
        if (func_8013D3FC(obj) != 0) {
            obj->state = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->state = 5;
        }
        break;
    case 5:
        func_800585F0(obj, func_8013D2B8(obj, 0x34, 8), 0, 0);
        if (obj->pathIdx == 0) {
            func_8013D4A8(obj);
        }
        Obj_ApplyVelocity_80055510(obj);
        break;
    }
    func_8013D3D0(obj);
}
