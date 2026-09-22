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
    u8 pad28[0xBB];
    u8 unkE3;
    u8 padE4[0x20];
    u16 unk104;
    u16 unk106;
    u8 pad108[0xC];
    s32 unk114;
    u8 pad118[8];
} Chan;

typedef struct Voice {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    u16 unkC;
    u8 padE[0x58];
} Voice;

typedef struct E1240 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E1240;

extern Chan D_8016F3F8[];
extern E1240 D_8016ED00[];
extern Voice D_8016E370[];
extern u8 *D_8016F3D4;

s16 func_801279C0(s16 id, u8 *data) {
    Chan *p = D_8016F3F8;
    s16 i;
    u8 j;
    u16 *h;

    if (((s32)data & 3) != 0) {
        goto fail;
    }
    i = -1;
    if (id & 0xFF80) {
        goto end;
    }
    if (*(s32 *)(data + 0xC) != 0x71735353) {
        goto end;
    }
    for (i = 0; i < 0x18; i++, p++) {
        if ((*(s32 *)&p->unk24 & 0xFF00FF) == 0) {
            goto found;
        }
    }
    p -= 0x18;
    i = 0;
loop:
    if (p->unk24 != 0) {
        goto next;
    }
    if (p->unk26 == 0) {
        goto found;
    }
    if (p->unkE3 == 0) {
        goto next;
    }
    for (j = 0; j < 0x18; j++) {
        if (D_8016E370[j].unk6 == i && D_8016E370[j].unkC == 1) {
            goto next;
        }
    }
found:
    if (D_8016ED00[id].unk0 == 0) {
        goto fail;
    }
    p->unk26 = 0;
    p->unk27 = 0;
    D_8016F3D4 = data;
    p->unk24 = 1;
    p->unk114 = 0;
    p->unk10 = data;
    p->unkC = 0x110;
    p->unk0 = D_8016F3D4[0x110];
    p->unk2 = D_8016F3D4[p->unkC + 1];
    p->unk3 = D_8016F3D4[p->unkC + 2];
    p->unk1 = p->unk0;
    p->unk20 = id;
    for (j = 0; j < 0x10; j++) {
        D_8016F3D4[j * 16 + 0x1E] = (D_8016F3D4[0] * D_8016F3D4[j * 16 + 0x13]) >> 8;
    }
    h = (u16 *)(data + 2);
    p->unk106 = h[0];
    p->unk104 = h[1];
    goto end;
next:
    i++;
    p++;
    if (i < 0x18) {
        goto loop;
    }
fail:
    i = -1;
end:
    return i;
}
