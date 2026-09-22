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

extern SndCtrl D_800F7680;
extern Xfer D_800E1840[];
extern s16 func_800A132C(u8, u32, u32, u32);

s16 func_800A1910(u32 src, u32 spu, u32 size) {
    SndCtrl *ctrl = &D_800F7680;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000 || (src & 3)) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_800E1840[ctrl->unk35 - 1].addr = src;
            D_800E1840[ctrl->unk35 - 1].size = size;
            D_800E1840[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_800A132C(0, src, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A1A0C(u32 spu, u32 dst, u32 size) {
    SndCtrl *ctrl = &D_800F7680;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_800E1840[ctrl->unk35 - 1].addr = dst;
            D_800E1840[ctrl->unk35 - 1].size = size | 0x80000000;
            D_800E1840[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_800A132C(1, dst, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}
