#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D088 {
    u16 anim0Start;                     // animTable[0].start
    u8 pad2[6]; // 0x02
    u16 anim2Start;                     // animTable[2].start
} Unk8013D088;

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);

void ZakoAI_Type67_InitSize_8013D000(Zako *z) {
    s32 type;

    Zako_SetTypeModel_80052058(z, 0x69);
    Zako_SetAnimSet_80052154(z, 0x69);
    type = z->type;
    z->turnSpeed = 0x5B;
    z->hitAnim = 2;
    z->attack = 1;

    switch (type) {
    case 0x67:
        z->size = 0x10;
        z->radius = 0x6E;
        z->shadowSize = 0x50;
        z->collFlags = -0x7DFD;
        z->life = 0x1E;
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim0Start;
        break;
    case 0x68:
        z->size = 0xC;
        z->radius = 0x37;
        z->shadowSize = 0x28;
        z->collFlags = -0x7DFE;
        z->life = 0x14;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim2Start;
        break;
    case 0x69:
        z->size = 7;
        z->radius = 0x1B;
        z->shadowSize = 0x14;
        z->collFlags = -0x7EFD;
        z->life = 2;
        z->drops = 0;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim2Start;
        break;
    }
}
