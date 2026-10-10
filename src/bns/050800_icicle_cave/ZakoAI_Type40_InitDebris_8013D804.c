#include "ctx.h"

typedef struct Unk88 {
    u8 pad[0x5C];
    s16 animFrame;                      // 0x5C animation frame posed by Model_PoseBones_800157A0 (zeroed)
    s16 unk5E;
    s16 unk60;                          // 0x60, where a Zako keeps SVECTOR dir (zako.h); InitDebris sets 0x60-0x66 to (0, 0, 0x1000, 3), but UpdateDebris turns the pieces with rotX..rotZ (RotMatrixYXZ) and nothing in this module reads 0x60-0x66
    s16 unk62;
    s16 unk64;                          // 0x64 (dir.vz in a Zako): 0x1000; the local passed is called scale but nothing in this module reads the field
    s16 unk66;                          // 0x66 (dir.pad in a Zako): 3; ZakoAI_Type26_BindShotModel also writes 3 there but then overwrites 0x60-0x67 with the source's dir (u60.blk copy)
    u8 pad68[0x20];
} Unk88;

extern Unk88 D_80141950_type40Debris[16];
extern void ZakoAI_Type40_UpdateDebris_8013DB40(void);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_SetTypeModel_80052058(Unk88 *, s32);
extern void Zako_GetAnimTable_800520C8(Unk88 *, s32);

void ZakoAI_Type40_InitDebris_8013D804(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (Zako_AddFrameHook_800575A8(ZakoAI_Type40_UpdateDebris_8013DB40) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;
        do {
            Zako_SetTypeModel_80052058(&D_80141950_type40Debris[i], 0x40);
            Zako_GetAnimTable_800520C8(&D_80141950_type40Debris[i], 0x40);
            D_80141950_type40Debris[i].animFrame = 0;
            D_80141950_type40Debris[i].unk62 = 0;
            D_80141950_type40Debris[i].unk60 = 0;
            D_80141950_type40Debris[i].unk64 = scale;
            D_80141950_type40Debris[i].unk66 = mode;
            i++;
        } while (i < 16);
    }
}
