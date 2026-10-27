#ifndef MEM_H
#define MEM_H

// Memory helpers: the small-block and bump allocators (src/game/system/mem.c) and Mem_ZeroWords.

// src/game/rooms/room_enter.c
extern void Mem_ZeroWords_80032728(int *arr, int count);

// src/game/system/mem.c
extern int Mem_GetBufBelowBumpPtrVar_8008C0E0(int size);
extern void Mem_Sfree_8008C144(void *ptr);
#ifndef DECLARES_Mem_Smalloc_8008C17C
extern u8 *Mem_Smalloc_8008C17C(s32 size);
#endif
extern u8 *Mem_BumpAlloc_8008C298(s32 size);
extern void Mem_Init_8008C0FC(void);
extern void Mem_SetBumpPtr_8008C138(s32 ptr);

#endif // MEM_H
