#include "ctx.h"

typedef struct Entry {
    s32 unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    u8 unk0A;
    u8 unk0B;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
} Entry;

typedef struct Thing {
    u8 unk00[0x7C];
    u16 unk7C;
    u16 unk7E;
    u16 unk80;
} Thing;

extern u16 D_800AE9D0_rand1;
extern Entry D_80145390_mortars[];
extern void Effect_Spawn_80069918(s32 arg0, s16 *arg1);

void SpecterLand_Boss2_LaunchMortar_8013F0A4(Thing *arg0) {
    Entry *p;
    s32 i;
    u16 r;
    u16 off;
    u8 val;

    p = D_80145390_mortars;
    i = 7;
    val = 1;
    for (; i >= 0; i--, p++) {
        if (p->unk0A == 0) {
            p->unk0A = val;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            off = (r >> 8) + 0xFF80;
            p->unk04 = arg0->unk7C + off;
            p->unk06 = arg0->unk7E;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            off = (r >> 8) + 0xFF80;
            p->unk08 = arg0->unk80 + off;
            p->unk0C = 0;
            p->unk10 = 0;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            p->unk0E = 0xFFA0 - ((r >> 8) & 0x3F);
            Effect_Spawn_80069918(0x112, &p->unk04);
            return;
        }
    }
}
