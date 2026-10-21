#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    s32 unk0;
    s32 unk4;
    s16 bone;                           // bone index for Zako_GetBonePoint_80051640 (D_800F47F0_poseMats)
    s16 vertex;                         // vertex index for Zako_GetBonePoint_80051640 (-1 = the bone origin)
} Entry;

extern Entry D_8013FC50_bonePoints[];

extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void Zako_GetBonePoint_80051640(Zako *, s32, s32, Entry *);

// D_800AF430_zakoHandlers[0x16] also holds 0x8013E134. That entry is Tranquil Temple's ZakoAI_Type16_Update, not this function.
s32 ZakoAI_Type6C_UpdateBonePoints_8013E134(Zako *z) {
    s32 i;

    if (((z->flags.w >> 2) & 1) == 0) {
        Matrix_FromDirXZ_80014824(&z->dir, z->boneMats);
        Model_PoseBones_800157A0(z, 3);

        for (i = 4; i >= 0; i--) {
            Zako_GetBonePoint_80051640(z, D_8013FC50_bonePoints[i].bone, D_8013FC50_bonePoints[i].vertex, &D_8013FC50_bonePoints[i]);
        }
    }
}
