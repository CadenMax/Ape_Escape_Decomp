#include "ctx.h"

typedef struct Elem {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x12];
    s32 unk70;
    u8 pad74[0x6];
    u8 unk7A;
    u8 unk7B;
    u8 pad7C[0x6];
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 pad91[3];
} Elem;

extern u16 D_800AE9D0_rand1;
extern Elem D_80141D20_seekers[];

void SpecterLand_BossSeekerSpawn_8013E1D0(s16 *pos, s32 type) {
    Elem *p;
    s32 i;

    p = D_80141D20_seekers;
    for (i = 0; i < 8; i++, p++) {
        if (p->unk84 == 0) {
            p->unk84 = 1;
            p->unk82 = i << 5;
            p->unk70 = 0;
            p->unk85 = 0;
            p->unk24 = pos[0];
            p->unk28 = pos[1];
            p->unk2C = pos[2];
            p->unk88 = 0;
            p->unk8A = 0;
            p->unk8C = 0;
            p->unk86 = 0xFFFF;
            p->unk7A = 0;
            p->unk7B = 0;
            p->unk90 = 2;
            p->unk83 = type;
            switch (type) {
            case 0:
                break;
            case 2:
                break;
            case 4:
                p->unk8E = 0;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                p->unk8F = ((D_800AE9D0_rand1 >> 8) & 0xF) + 8;
                break;
            }
            p->unk5C = 0;
            return;
        }
    }
}
