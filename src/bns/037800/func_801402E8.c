#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern void func_80140214(Zako *);
extern void func_80058154(Zako *, s32);
extern void func_8013F844(Zako *);
extern void func_8013FDF0(Zako *);
extern void func_801400B0(Zako *);
extern void func_8013FF1C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void func_8013FA90(Zako *, SVECTOR *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013FE94(Zako *);
extern void func_8013FE4C(Zako *);
extern void func_8013FD9C(Zako *, s32);
extern void func_80140150(Zako *);

void func_801402E8(Zako *obj) {
    SVECTOR v;

    if (!((obj->flags.w >> 3) & 1)) {
        func_80140214(obj);
        obj->flags.w |= 8;
    }
    func_80058154(obj, obj->unk44);
    func_8013F844(obj);
    switch (obj->state) {
    case 1:
        func_8013FDF0(obj);
        break;
    case 2:
        func_801400B0(obj);
        break;
    case 3:
        func_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_8013FA90(obj, &v);
            if (Player_WithinXZ_80057114(v.vx, v.vz, 0x400) != 0) {
                obj->state = 4;
                obj->anim = 2;
                obj->animFrame = ((Entry *)obj->animTable)[2].unk0;
                obj->turnSpeed = 5;
                obj->flags.w &= ~1;
            }
        }
        break;
    case 4:
        func_8013FF1C(obj);
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].unk2) {
            obj->state = 5;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].unk0;
        }
        break;
    case 5:
        func_8013FE94(obj);
        func_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (obj->flags.w & 1) {
                func_8013FE4C(obj);
            }
        }
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].unk2) {
            obj->state = 3;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].unk0;
            Obj_Countdown_800558AC(obj, 0x3C);
        }
        break;
    case 7:
        func_8013FD9C(obj, 0);
        func_80140150(obj);
        func_8013FDF0(obj);
        break;
    }
}
