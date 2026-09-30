#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 unk0;
    u16 unk2;
} Anim;

typedef struct {
    u8 pad0[0x19];
    s8 unk19;
    u8 pad1A[3];
    s8 unk1D;
} Struct800E7890;

typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3;
} Struct800AF410;

extern Struct800E7890 D_800E7890_zakoCtl;
extern Struct800AF410 D_800AF410[];

extern void func_800529C0(void);
extern s16 func_800527AC(Zako *);
extern void func_80052678(Zako *);
extern s32 func_800526A8(Zako *, s16);
extern s32 func_80052820(Zako *);

#define ABSDIFF(a, b) (((a) - (b)) < 0 ? ((b) - (a)) : ((a) - (b)))

u16 func_80052A44(Zako *obj) {
    s16 ground;
    u16 r;
    s32 v;
    s32 t;

    if (obj->kbMode == 0) {
        func_800529C0();
        return 0;
    }
    obj->unk85++;
    if (!((obj->flags.w >> 20) & 1)) {
        ground = func_800527AC(obj);
        func_80052678(obj);
        switch (obj->kbMode) {
        case 4:
            if (func_800526A8(obj, ground) != 0)
                obj->flags.w |= 0x100000;
            v = obj->velY;
            if (D_800E7890_zakoCtl.unk19 == 1)
                t = v + D_800E7890_zakoCtl.unk1D;
            else
                t = v + D_800AF410[obj->kbIndex].unk2;
            obj->velY = t;
            break;
        case 5:
            if (func_80052820(obj) != 0 || ABSDIFF(obj->posY, ground) > 0x80)
                obj->flags.w |= 0x100000;
            obj->posY = ground;
            break;
        }
        return 1;
    } else {
        if (obj->animFrame == ((Anim *)obj->animTable)[obj->anim].unk2)
            return 2;
    }
}
