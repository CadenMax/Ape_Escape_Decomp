#include "ctx.h"

typedef struct {
    s32 unk0;
    void *unk4;
    u32 unk8;
} UnkEntry;

typedef struct {
    char pad0[0x1C];
    u16 unk1C;
    char pad1E[0x17];
    u8 unk35;
} UnkStruct801806C0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkHeader;

extern UnkStruct801806C0 D_801806C0;
extern UnkEntry D_8017EAC0[];
extern UnkEntry D_8017E4C0[];
extern void func_801329F8(s32, s32, s32, u32);

s16 func_80133230(s32 arg0, UnkHeader *arg1, u32 arg2) {
    UnkStruct801806C0 *p;
    s32 size;
    s16 ret;
    u8 i;

    p = &D_801806C0;
    if (arg0 & 3) {
        goto error;
    }
    if ((s32)arg1 & 3) {
        goto error;
    }
    if (arg2 > 0x80000) {
        goto error;
    }
    if (arg2 & 0xF) {
        goto error;
    }
    size = arg1->unk4;
    if (arg1->unkC != 0x64685353) {
        goto error;
    }
    if (p->unk1C != 0) {
        p->unk35++;
        if (p->unk35 <= 0x20) {
            D_8017EAC0[p->unk35 - 1].unk0 = arg0;
            D_8017EAC0[p->unk35 - 1].unk4 = (void *)size;
            D_8017EAC0[p->unk35 - 1].unk8 = arg2;
        } else {
            p->unk35--;
            goto error;
        }
    } else if (size != 0) {
        func_801329F8(0, arg0, size, arg2);
    } else {
        p->unk1C = 0;
    }
    for (i = 0; i < 0x7F; i++) {
        if (D_8017E4C0[i].unk0 == 0) {
            D_8017E4C0[i].unk0 = 1;
            D_8017E4C0[i].unk4 = arg1;
            D_8017E4C0[i].unk8 = arg2 >> 3;
            break;
        }
    }
    ret = i;
    goto end;
error:
    ret = -1;
end:
    return ret;
}
