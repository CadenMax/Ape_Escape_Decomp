#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u16 unk8;
} UnkStruct8007169C;

typedef struct {
    u8 pad0[0x18];
    void *unk18;
} UnkStruct800BBD14;

extern UnkStruct800BBD14 D_800BBD14_messageModel;
extern void Model_Bind_80015AE0(void *, void *);

// Room_Enter room-file section 16: builds model D_800BBD14_messageModel (Model_Bind_80015AE0) and its animation pointer; used by MessageObj_DrawAll_80071A58 for entry types 0/1.
void MessageObj_BindModel_8007169C(UnkStruct8007169C *arg0) {
    Model_Bind_80015AE0(&D_800BBD14_messageModel, (void *)((s32)arg0 + arg0->unk4 * 4));
    D_800BBD14_messageModel.unk18 = (void *)((s32)arg0 + arg0->unk8 * 4);
}
