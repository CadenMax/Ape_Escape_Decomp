#include "ctx.h"

typedef struct {
    char pad[4];
    u16 modelOfs;                       // word offset of the model data in the section
    char pad2[2];
    u16 animOfs;                        // word offset of the animation data
} UnkArg800716F4;

typedef struct {
    char pad[0x18];
    void *animData;                     // MessageObjModel.animData
} Struct_800BBD84;

extern Struct_800BBD84 D_800BBD84_messageModel2;
extern void Model_Bind_80015AE0(void *, s32);

// Room_Enter room-file section 17: builds model D_800BBD84_messageModel2; used by MessageObj_DrawAll_80071A58 for every entry type except 0 and 1.
void MessageObj_BindType2Model_800716F4(UnkArg800716F4 *sec) {
    Model_Bind_80015AE0(&D_800BBD84_messageModel2, (s32)((char *)sec + sec->modelOfs * 4));
    D_800BBD84_messageModel2.animData = (void *)((char *)sec + sec->animOfs * 4);
}
