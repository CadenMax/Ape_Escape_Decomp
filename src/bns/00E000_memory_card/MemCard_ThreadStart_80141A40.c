#include "ctx.h"

typedef struct Entry {
    u8 pad[0x94];
    s32 sr;                             // TCB reg[R_SR] (status register), set to 0x404
    u8 pad2[0x28];
} Entry;

typedef struct Holder {
    s32 unk0;
    s32 unk4;
    s32 **tcbh;                         // SysToT[1].head: the TCBH whose first word is the current TCB
    s32 unkC;
    Entry *tcb;                         // SysToT[2].head: the TCB array
} Holder;

extern s32 func_8002F220(void);
extern s32 EnterCriticalSection(void);
extern s32 OpenTh(s32, s32, s32);
extern s32 ExitCriticalSection(void);

extern Holder *D_80141BA0_processTable;
extern s32 *D_80141BB0_mainTcb;
extern s32 **D_80141BB4_currentTcbSlot;
extern s32 D_80141BB8_threadId;
extern s16 D_80141BBC_threadActive;

s32 MemCard_ThreadStart_80141A40(s32 entry) {
    Entry *p;
    s32 **tcbSlot;
    s32 gp;

    gp = func_8002F220();
    EnterCriticalSection();
    D_80141BB8_threadId = OpenTh(entry, 0x801EFFF0, gp);
    ExitCriticalSection();
    D_80141BBC_threadActive = 1;
    p = (Entry *) ((s32) D_80141BA0_processTable->tcb + (u16) D_80141BB8_threadId * sizeof(Entry));
    p->sr = 0x404;
    tcbSlot = D_80141BA0_processTable->tcbh;
    D_80141BB4_currentTcbSlot = tcbSlot;
    D_80141BB0_mainTcb = *tcbSlot;
    return 0;
}
