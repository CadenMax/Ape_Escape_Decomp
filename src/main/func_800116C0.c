#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    s16 unk2;
    s32 unk4;
} Entry;

typedef struct Struct800E3950 {
    s32 unk00;
    char pad04[0x18];
    u32 unk1C;
    s32 unk20;
    char pad24[0x28];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
} Struct800E3950;

extern Struct800E3950 D_800E3950;
extern void func_80011970(s16, s32);
extern void Cd_ReadFile_800112E4(u16, s32);

s32 func_800116C0(void) {
    Entry *e;
    Entry *e2;

    if (D_800E3950.unk00 == 0) {
        e = (Entry *)((D_800E3950.unk20 * 8) + D_800E3950.unk1C);
        func_80011970(e->unk2, e->unk4);
        e2 = (Entry *)((++D_800E3950.unk20 * 8) + D_800E3950.unk1C);
        if (e2->unk2 < 0) {
            D_800E3950.unk54 = D_800E3950.unk4C;
            return -1;
        }
        Cd_ReadFile_800112E4(e2->unk0, e2->unk4);
    }
    return 0;
}
