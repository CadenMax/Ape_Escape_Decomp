#include "ctx.h"

typedef struct {
    s16 unk0;
    u16 unk2;
} Anim;

typedef struct {
    u8 pad0[0x28];
    s32 y;
    u8 pad2C[0x30];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[2];
    u8 unk82;
    u8 unk83;
    u8 pad84;
    u8 unk85;
    u8 pad86[2];
    Anim *unk88;
    u8 pad8C[0xA];
    s16 unk96;
    u8 pad98[0x48];
    u32 flags;
} Actor;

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
extern s16 func_800527AC(Actor *);
extern void func_80052678(Actor *);
extern s32 func_800526A8(Actor *, s16);
extern s32 func_80052820(Actor *);

#define ABSDIFF(a, b) (((a) - (b)) < 0 ? ((b) - (a)) : ((a) - (b)))

u16 func_80052A44(Actor *obj) {
    s16 ground;
    u16 r;
    s32 v;
    s32 t;

    if (obj->unk82 == 0) {
        func_800529C0();
        return 0;
    }
    obj->unk85++;
    if (!((obj->flags >> 20) & 1)) {
        ground = func_800527AC(obj);
        func_80052678(obj);
        switch (obj->unk82) {
        case 4:
            if (func_800526A8(obj, ground) != 0)
                obj->flags |= 0x100000;
            v = obj->unk96;
            if (D_800E7890_zakoCtl.unk19 == 1)
                t = v + D_800E7890_zakoCtl.unk1D;
            else
                t = v + D_800AF410[obj->unk83].unk2;
            obj->unk96 = t;
            break;
        case 5:
            if (func_80052820(obj) != 0 || ABSDIFF(obj->y, ground) > 0x80)
                obj->flags |= 0x100000;
            obj->y = ground;
            break;
        }
        return 1;
    } else {
        if (obj->unk5C == obj->unk88[obj->unk7F].unk2)
            return 2;
    }
}
