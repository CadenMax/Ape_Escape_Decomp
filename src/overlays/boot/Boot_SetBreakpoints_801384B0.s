/*
 * BNS overlay 007000: COP0 breakpoint-register setup for the LibCrypt check.
 *
 * Handwritten assembly: five mtc0 writes no compiler emits, and its jr $ra
 * delay slot is left empty. BPC ($3) = 0x1F000000, BPCM ($11) and BDA ($5)
 * = 0x1FFC0000, BDAM ($9) = 0x801384E0 (the sector list that follows this
 * routine, read by Boot_ReadLibCryptKey_80138520), DCIC ($7) = 0xE1800000.
 * Called from Boot_CheckLibCrypt_80136920 (docs/boot.md). The disassembly
 * carried it as data words until 2026-10-24 (docs/hidden-code.md). Listed in
 * tools/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	Boot_SetBreakpoints_801384B0
.ent	Boot_SetBreakpoints_801384B0
Boot_SetBreakpoints_801384B0:
	lui     $v0, 0x1F00
	mtc0    $v0, $3
	lui     $v0, 0x1FFC
	mtc0    $v0, $11
	mtc0    $v0, $5
	lui     $v0, %hi(D_801384E0)
	addiu   $v0, $v0, %lo(D_801384E0)
	mtc0    $v0, $9
	lui     $v0, 0xE180
	mtc0    $v0, $7
	jr      $ra
	 nop
.end	Boot_SetBreakpoints_801384B0
