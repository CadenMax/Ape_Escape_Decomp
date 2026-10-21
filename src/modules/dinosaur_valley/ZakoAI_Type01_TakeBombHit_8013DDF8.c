#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} Unk88;

extern s32 D_80141158_type01BombHit;
extern s32 D_80141160_type01StopAngle;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type01_TakeBombHit_8013DDF8(Zako *z) {
    Unk88 *anims;
    s32 life;
    u8 left;

    if ((D_80141158_type01BombHit != 0) && (z->state != 2)) {
        anims = (Unk88 *)z->animTable;
        life = z->life;
        z->state = 2;
        z->anim = 2;
        z->animFrame = anims->anim2Start;
        z->status = 2;

        if (life != 0) {
            left = life - 1;
            z->life = left;

            if (left == 0) {
                D_80141160_type01StopAngle = (z->orbitAngle + 0x800) % 0x1000;
                Obj_PlaySE_80055424(z, 0x4E);
            }
        }
    }

    D_80141158_type01BombHit = 0;
}
