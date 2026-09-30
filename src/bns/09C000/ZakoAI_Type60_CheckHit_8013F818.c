#include "ctx.h"
#include "zako.h"

typedef struct Obj721D0 {
    u8 pad0[0x24];
    s16 unk24;
} Obj721D0;

extern Obj721D0 *Collision_GetShape_800721D0(int);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void ZakoAI_Type60_BurstDebris_8013F418(Zako *);
extern void Zako_Defeat_80051F3C(Zako *);

void ZakoAI_Type60_CheckHit_8013F818(Zako *arg0) {
    if ((arg0->contact >> 28) == 0xB) {
        if ((Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF)->unk24 & 0xFF00) != 0xD00) {
            Obj_PlaySE_80055424(arg0, 0x15);
            ZakoAI_Type60_BurstDebris_8013F418(arg0);
            Zako_Defeat_80051F3C(arg0);
            Obj_PlaySE_80055424(arg0, 0x69);
            arg0->life = 0;
        }
    }
}
