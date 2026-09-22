#include "ctx.h"

typedef struct SndCtrl {
    u8 pad0[0x1C];
    u16 unk1C;
    u8 pad1E[0x35 - 0x1E];
    u8 unk35;
} SndCtrl;

typedef struct Xfer {
    u32 addr;
    u32 size;
    u32 spu;
} Xfer;

extern SndCtrl D_801806C0;
extern Xfer D_8017EAC0[];
extern s16 func_801329F8(u8, u32, u32, u32);

s16 func_80133004(u32 src, u32 spu, u32 size) {
    SndCtrl *ctrl = &D_801806C0;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000 || (src & 3)) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_8017EAC0[ctrl->unk35 - 1].addr = src;
            D_8017EAC0[ctrl->unk35 - 1].size = size;
            D_8017EAC0[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_801329F8(0, src, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80133100(u32 spu, u32 dst, u32 size) {
    SndCtrl *ctrl = &D_801806C0;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_8017EAC0[ctrl->unk35 - 1].addr = dst;
            D_8017EAC0[ctrl->unk35 - 1].size = size | 0x80000000;
            D_8017EAC0[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_801329F8(1, dst, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

