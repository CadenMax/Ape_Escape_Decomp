#include "ctx.h"

typedef struct Sub8013F130 {
    u8 unk00[0xC];
    s8 unk0C;
    u8 unk0D[3];
} Sub8013F130;

typedef struct Entry8013F130 {
    u8 unk00[0x74];
    Sub8013F130 sub;
} Entry8013F130;

extern Entry8013F130 D_80144598_bomb[];
extern void TVTower_BindActorModel_8013D1F0(s32, Entry8013F130 *, Sub8013F130 *);

void TVTower_Boss_InitBomb_8013F130(void) {
    s32 i;
    Entry8013F130 *e;
    Sub8013F130 *s;

    i = 0;
    e = D_80144598_bomb;
    s = &D_80144598_bomb[0].sub;
    while (i < 1) {
        TVTower_BindActorModel_8013D1F0(3, e, s);
        s->unk0C = 0;
        i++;
        s = (Sub8013F130 *)((u8 *)s + 0x84);
        e = (Entry8013F130 *)((u8 *)e + 0x84);
    }
}
