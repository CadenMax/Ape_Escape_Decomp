#include "ctx.h"

extern void *D_8013C218_ringBuf;
extern void *Mem_Smalloc_8008C17C(int);
extern void func_80025E10(void *, int);
extern void func_80025E40(int, int, int, int, int);

void Cutscene_StreamInit_80136000(void *arg0, s32 nSectors) {
    s32 count;

    count = nSectors;
    if (count == 0) {
        count = 0x28;
    }
    if (D_8013C218_ringBuf == 0) {
        D_8013C218_ringBuf = Mem_Smalloc_8008C17C(count << 11);
    }
    func_80025E10(D_8013C218_ringBuf, count);
    func_80025E40(0, 0, -1, 0, 0);
}
