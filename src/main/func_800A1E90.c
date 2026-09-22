#include "ctx.h"

typedef struct Chan {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    u8 *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u8 pad28[0xDC];
    u16 unk104;
    u16 unk106;
    u8 pad108[0xC];
    s32 unk114;
    u8 pad118[8];
} Chan;

typedef struct E1240 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E1240;

extern Chan D_800F5B80[];
extern E1240 D_800E1240[];
extern u8 *D_800E1914;

s16 func_800A1E90(s16 id, u8 *data) {
    Chan *p = D_800F5B80;
    u16 i;
    u16 j;
    u16 *h;

    if (((s32)data & 3) == 0) {
        if (!(id & 0xFF80) && *(s32 *)(data + 0xC) == 0x71735353) {
            i = 0;
            for (; i < 0x18; i++, p++) {
                if ((*(s32 *)&p->unk24 & 0xFF00FF) == 0) {
                    if (D_800E1240[id].unk0 == 0) {
                        break;
                    }
                    p->unk26 = 0;
                    p->unk27 = 0;
                    D_800E1914 = data;
                    p->unk24 = 1;
                    p->unk114 = 0;
                    p->unk10 = data;
                    p->unkC = 0x110;
                    p->unk0 = D_800E1914[0x110];
                    p->unk2 = D_800E1914[p->unkC + 1];
                    p->unk3 = D_800E1914[p->unkC + 2];
                    p->unk1 = p->unk0;
                    p->unk20 = id;
                    for (j = 0; j < 0x10; j++) {
                        D_800E1914[j * 16 + 0x1E] = (D_800E1914[0] * D_800E1914[j * 16 + 0x13]) >> 8;
                    }
                    h = (u16 *)(data + 2);
                    p->unk106 = h[0];
                    p->unk104 = h[1];
                    goto done;
                }
            }
        }
    }
    i = -1;
done:
    return i;
}
