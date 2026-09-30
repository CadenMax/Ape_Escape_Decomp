#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

extern s32 D_80140BC0;

extern void func_8013DA40(void);
extern void func_80058154(Zako *, s16);
extern void func_8013D81C(Zako *);
extern void func_8013D870(Zako *);
extern void func_8013DC58(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_8013D6A4(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void func_8013D918(Zako *);

void func_8013DCA0(Zako *e) {
    s32 frame;
    s32 start;
    u8 idx;

    if (((e->flags.w >> 3) & 1) == 0) {
        func_8013DA40();
        e->flags.w |= 8;
    }
    func_80058154(e, e->unk44);
    if (e->unkCF == 4) {
        func_8013D81C(e);
        e->unkCF = 0;
        return;
    }
    if (D_80140BC0 == 0) {
        e->unk5E = 1;
    }
    switch (e->state) {
    case 1:
        func_8013D870(e);
        func_8013DC58(e);
        if ((e->contact >> 28) == 11) {
            e->state = 3;
        }
        break;
    case 3:
        if (e->anim == 0) {
            e->animFrame = e->animFrame + 1;
            func_8013DC58(e);
        } else {
            start = ((AnimRange *)e->animTable)[e->anim].start;
            frame = e->animFrame;
            if (frame == start + 0x20) {
                Obj_PlaySE_80055424(e, 0xAE);
            } else if (frame == start + 0x41) {
                func_8013D6A4(e);
            }
        }
        idx = e->anim;
        if (e->animFrame >= ((AnimRange *)e->animTable)[idx].end) {
            if (idx == 0) {
                e->anim = 2;
                e->animFrame = ((AnimRange *)e->animTable)[2].start;
            } else {
                e->state = 1;
                e->anim = 0;
                e->animFrame = ((AnimRange *)e->animTable)[0].start;
            }
        }
        break;
    case 4:
        if (e->countdown & 1) {
            Zako_LoadModel_80052058(e, 7);
        } else {
            Zako_LoadModel_80052058(e, 0x81);
        }
        func_8013DC58(e);
        if (Obj_Countdown_800558AC(e, -1) == 0) {
            Zako_LoadModel_80052058(e, 7);
            e->state = 1;
        }
        break;
    }
    func_8013D918(e);
}
