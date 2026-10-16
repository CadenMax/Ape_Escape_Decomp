#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 modelOfs;                       // word offset of the model data in the section
    u16 unk6;
    u16 animOfs;                        // word offset of the animation data
} UnkStruct8007169C;

typedef struct {
    u8 pad0[0x18];
    void *animData;                     // MessageObjModel.animData
} UnkStruct800BBD14;

extern UnkStruct800BBD14 D_800BBD14_messageModel;
extern void Model_Bind_80015AE0(void *, void *);

// Room_Enter room-file section 16: builds model D_800BBD14_messageModel (Model_Bind_80015AE0) and its animation pointer; used by MessageObj_DrawAll_80071A58 for entry types 0/1.
void MessageObj_BindModel_8007169C(UnkStruct8007169C *sec) {
    Model_Bind_80015AE0(&D_800BBD14_messageModel, (void *)((s32)sec + sec->modelOfs * 4));
    D_800BBD14_messageModel.animData = (void *)((s32)sec + sec->animOfs * 4);
}
