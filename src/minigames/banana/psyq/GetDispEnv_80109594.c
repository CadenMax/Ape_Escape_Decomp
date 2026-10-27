// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_memcpy
#include "ctx.h"
#include "libgpu.h"

// Declared as taking 3 arguments (Sony's declaration in libc.h: void *memcpy()): the shipped code in this file needs
// it.
extern void *memcpy(void *, void *, s32);

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u8 D_801164B4_gpuDispEnv[];

void *GetDispEnv_80109594(void *env) {
    memcpy(env, D_801164B4_gpuDispEnv, 0x14);
    return env;
}
