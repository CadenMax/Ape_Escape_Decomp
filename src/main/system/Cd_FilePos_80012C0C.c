#include "ctx.h"

typedef struct UnkStruct80012C0C {
    s32 unk0;
    s32 unk4;
} UnkStruct80012C0C;

extern u32 D_800B7F10_fileTable[];
extern UnkStruct80012C0C *func_80025C80(u32, UnkStruct80012C0C *);

UnkStruct80012C0C *Cd_FilePos_80012C0C(UnkStruct80012C0C *pos, s32 file) {
    UnkStruct80012C0C *ret;

    ret = func_80025C80(D_800B7F10_fileTable[file] & 0xFFFFF, pos);
    ret = pos;
    ret->unk4 = (D_800B7F10_fileTable[file] >> 20) << 11;
    return ret;
}
