#include "ctx.h"

extern s32 func_80010CA4(void);
extern u32 D_800DFEBC;

s32 func_800965F4(s32 arg0) {
    __asm__(
        ".set noreorder\n"
        "addiu $sp, $sp, -0x18\n"
        "sw $ra, 0x10($sp)\n"
        "jal func_80010CA4\n"
        "nop\n"
        "lui $3, %hi(D_800DFEB8)\n"
        "lw $3, %lo(D_800DFEB8)($3)\n"
        "lw $ra, 0x10($sp)\n"
        "srlv $3, $3, $2\n"
        "andi $2, $3, 1\n"
        "jr $ra\n"
        "addiu $sp, $sp, 0x18\n"
        "lui $5, %hi(D_800DFEBC)\n"
        "addiu $2, $zero, 1\n"
        "lw $3, %lo(D_800DFEBC)($5)\n"
        "sllv $2, $2, $4\n"
        "or $3, $3, $2\n"
        "lui $2, %hi(D_800E07F0)\n"
        "sw $3, %lo(D_800E07F0)($2)\n"
        "addu $2, $zero, $zero\n"
        "jr $ra\n"
        "sw $3, %lo(D_800DFEBC)($5)\n"
        ".set reorder\n"
    );
    return (D_800DFEBC >> arg0) & 1;
}
