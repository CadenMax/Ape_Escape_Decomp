#include "ctx.h"

typedef struct Unk88 {
    u8 pad[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[0x20];
} Unk88;

extern Unk88 D_80141950_type40Debris[16];
extern void ZakoAI_Type40_UpdateDebris_8013DB40(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_LoadModel_80052058(Unk88 *, s32);
extern void Zako_LoadAnims_800520C8(Unk88 *, s32);

void ZakoAI_Type40_InitDebris_8013D804(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (Zako_AddFrameHook_800575A8(ZakoAI_Type40_UpdateDebris_8013DB40) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;
        do {
            Zako_LoadModel_80052058(&D_80141950_type40Debris[i], 0x40);
            Zako_LoadAnims_800520C8(&D_80141950_type40Debris[i], 0x40);
            D_80141950_type40Debris[i].unk5C = 0;
            D_80141950_type40Debris[i].unk62 = 0;
            D_80141950_type40Debris[i].unk60 = 0;
            D_80141950_type40Debris[i].unk64 = scale;
            D_80141950_type40Debris[i].unk66 = mode;
            i++;
        } while (i < 16);
    }
}
