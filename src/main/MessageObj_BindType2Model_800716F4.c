#include "ctx.h"

typedef struct {
    char pad[4];
    u16 unk4;
    char pad2[2];
    u16 unk8;
} UnkArg800716F4;

typedef struct {
    char pad[0x18];
    void *unk18;
} Struct_800BBD84;

extern Struct_800BBD84 D_800BBD84_messageModel2;
extern void Model_Bind_80015AE0(void *, s32);

// Room_Enter room-file section 17: builds model D_800BBD84_messageModel2; used by MessageObj_DrawAll_80071A58 for entry type 2.
void MessageObj_BindType2Model_800716F4(UnkArg800716F4 *arg0) {
    Model_Bind_80015AE0(&D_800BBD84_messageModel2, (s32)((char *)arg0 + arg0->unk4 * 4));
    D_800BBD84_messageModel2.unk18 = (void *)((char *)arg0 + arg0->unk8 * 4);
}
