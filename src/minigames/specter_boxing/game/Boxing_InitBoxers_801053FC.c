// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80159FA0_boxerModelCopies
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Declared as `u8 D_80159FA0_boxerModelCopies[][0x7400]` (boxing.h declares `u8 D_80159FA0_boxerModelCopies[]`): the
// shipped code in this file needs it.
extern u8 D_80159FA0_boxerModelCopies[][0x7400];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_801613A0_boxer2ModelCopy[];

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135D2C_downTimer = 0;
s16 D_80135D2E_downCount = 0;
u8 D_8014B7A0_boxerModelBufs[2][0x7400];

// A boxer model file (a BXSARU.BIN entry): byte offsets of the model and of its skeleton data.
typedef struct BoxerModelFile {
    s32 modelOfs;
    s32 skeletonOfs;
} BoxerModelFile;

void Boxing_InitBoxers_801053FC(void) {
    Boxer *p = D_80146380_boxers;
    Boxer *q;
    Boxer *r;
    u8 *d;
    u16 v;

    p[0].z = -0x80;
    p[0].slot = 0;
    p[0].x = 0;
    p[0].y = 0;
    p[0].facing = 0;
    p[1].slot = 1;
    p[1].x = 0;
    p[1].y = 0;

    if (p[1].id >= 0x14) {
        p[1].z = 0x78;
    } else {
        p[1].z = 0x80;
    }

    q = D_80146380_boxers;
    q[1].facing = 0x800;
    d = D_8014B7A0_boxerModelBufs[0];
    q[0].skeleton = d + ((BoxerModelFile *)d)->skeletonOfs;
    q[0].model[0] = d + ((BoxerModelFile *)d)->modelOfs;
    d = D_80159FA0_boxerModelCopies[0];
    q[0].model[1] = d + ((BoxerModelFile *)d)->modelOfs;
    d -= sizeof(D_80159FA0_boxerModelCopies[0]); // back one buffer: boxer 1's model, D_8014B7A0_boxerModelBufs[1]
    q[1].skeleton = d + ((BoxerModelFile *)d)->skeletonOfs;
    q[1].model[0] = d + ((BoxerModelFile *)d)->modelOfs;
    d = D_801613A0_boxer2ModelCopy;
    q[1].model[1] = d + ((BoxerModelFile *)d)->modelOfs;
    Boxing_InitBoxerPrims_80104FF0(&q[0], 0);
    Boxing_ResetBoxerState_80104DC8(&q[0], 0);
    q[0].downTimer = 0;
    q[0].anim = D_80135D84_anims + *(s32 *)D_80135D84_anims;
    q[0].animFrame = 0;
    q[0].altHeadIndex = 0;
    Boxing_InitCpuParams_8011311C(&q[0], 0);
    r = &q[1];
    Boxing_InitBoxerPrims_80104FF0(r, 1);
    Boxing_ResetBoxerState_80104DC8(r, 0);
    r->downTimer = 0;
    r->anim = D_80135D84_anims + *(s32 *)D_80135D84_anims;
    r->animFrame = 0;
    r->altHeadIndex = 0;
    Boxing_InitCpuParams_8011311C(r, 0);
    D_80135D2C_downTimer = D_80135D2E_downCount = 0;

    if (!(D_80135D08_gameFlags & BOXING_GAME_VS_MODE)) {
        v = D_80135D0C_menuPadPort;
        q[0].padPort = v;
        v ^= 1;
    } else {
        v = 1;
        q[0].padPort = 0;
    }

    q[1].padPort = v;
}
