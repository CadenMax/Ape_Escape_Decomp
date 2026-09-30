#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u8 unk0[0x8];
    u16 unk8;
} Unk88;

extern s32 D_80141158_type01BombHit;
extern s32 D_80141160_type01StopAngle;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type01_TakeBombHit_8013DDF8(Zako *arg0) {
    Unk88 *p;
    s32 count;
    u8 next;

    if ((D_80141158_type01BombHit != 0) && (arg0->state != 2)) {
        p = (Unk88 *)arg0->animTable;
        count = arg0->life;
        arg0->state = 2;
        arg0->anim = 2;
        arg0->animFrame = p->unk8;
        arg0->status = 2;
        if (count != 0) {
            next = count - 1;
            arg0->life = next;
            if (next == 0) {
                D_80141160_type01StopAngle = (arg0->orbitAngle + 0x800) % 0x1000;
                Obj_PlaySE_80055424(arg0, 0x4E);
            }
        }
    }
    D_80141158_type01BombHit = 0;
}
