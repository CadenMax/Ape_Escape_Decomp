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

extern SndCtrl D_80170F00;
extern Xfer D_8016F300[];
extern s16 func_80126ED8(u8, u32, u32, u32);

s16 func_801274E4(u32 src, u32 spu, u32 size) {
    SndCtrl *ctrl = &D_80170F00;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000 || (src & 3)) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_8016F300[ctrl->unk35 - 1].addr = src;
            D_8016F300[ctrl->unk35 - 1].size = size;
            D_8016F300[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_80126ED8(0, src, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_801275E0(u32 spu, u32 dst, u32 size) {
    SndCtrl *ctrl = &D_80170F00;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000) {
        goto fail;
    }
    if (ctrl->unk1C != 0) {
        if (++ctrl->unk35 <= 0x20) {
            D_8016F300[ctrl->unk35 - 1].addr = dst;
            D_8016F300[ctrl->unk35 - 1].size = size | 0x80000000;
            D_8016F300[ctrl->unk35 - 1].spu = spu;
            ret = 0;
            goto end;
        }
        ctrl->unk35--;
        goto fail;
    }
    func_80126ED8(1, dst, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}
