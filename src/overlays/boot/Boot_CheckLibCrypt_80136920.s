/*
 * BNS overlay 007000: startup check around a COP0 block.
 *
 * The surrounding logic is ordinary compiler output, but the middle is a
 * handwritten block: `mfc0 $t4, $3` (BPC, the breakpoint-on-execute register)
 * builds a key that an `addi` loop XORs over the 0x200 words at D_80136B70,
 * which the function then compares against the copy 0x800 bytes later. The
 * project allows no inline asm in C, so the whole function stays assembly.
 * Listed in tools/data/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	Boot_CheckLibCrypt_80136920
.ent	Boot_CheckLibCrypt_80136920
Boot_CheckLibCrypt_80136920:
	addiu   $sp, $sp, -0x20
	sw      $ra, 0x18($sp)
	jal     Boot_SetBreakpoints_801384B0
	 nop
	addiu   $v0, $zero, 0x20
	sb      $v0, 0x10($sp)
	addiu   $a0, $zero, 0xE
.L8013693C:
	addiu   $a1, $sp, 0x10
	jal     func_8002431C
	 addu    $a2, $a1, $zero
	beqz    $v0, .L8013693C
	 addiu   $a0, $zero, 0xE
	jal     func_8002E540
	 addu    $a0, $zero, $zero
	jal     func_8002E540
	 addiu   $a0, $zero, 0xC
	jal     Boot_ReadLibCryptKey_80138520
	 nop
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	lui     $a2, %hi(D_800A6D9C_CD_cbready)
	lw      $v0, %lo(D_800A6D98_CD_cbsync)($a0)
	lw      $v1, %lo(D_800A6D9C_CD_cbready)($a2)
	nop
	or      $v0, $v0, $v1
	beqz    $v0, .L801369A4
	 addu    $a1, $a0, $zero
	addu    $a0, $a2, $zero
.L8013698C:
	lw      $v0, %lo(D_800A6D98_CD_cbsync)($a1)
	lw      $v1, %lo(D_800A6D9C_CD_cbready)($a0)
	nop
	or      $v0, $v0, $v1
	bnez    $v0, .L8013698C
	 nop
.L801369A4:
	jal     func_80136A50
	 nop
	lui     $t2, %hi(D_80136B70)
	addiu   $t2, $t2, %lo(D_80136B70)
	mfc0    $t4, $3
	or      $t5, $zero, $t2
	sll     $t4, $t4, 16
	srl     $t6, $t4, 16
	or      $t4, $t4, $t6
	ori     $t6, $zero, 0x200
.L801369CC:
	lw      $t7, 0x0($t5)
	addi    $t6, $t6, -0x1
	xor     $t7, $t7, $t4
	sw      $t7, 0x0($t5)
	addi    $t5, $t5, 0x4
	bnez    $t6, .L801369CC
	 nop
	addu    $a2, $zero, $zero
	lui     $v0, %hi(D_800F4410_gameHi)
	addiu   $t1, $v0, %lo(D_800F4410_gameHi)
	addiu   $t0, $zero, 0x1
	lui     $v0, %hi(D_80136B70)
	addiu   $a3, $v0, %lo(D_80136B70)
	addu    $a1, $a3, $zero
	addiu   $a0, $zero, 0x800
.L80136A08:
	addu    $v0, $a0, $a3
	lw      $v1, 0x0($a1)
	lw      $v0, 0x0($v0)
	nop
	beq     $v1, $v0, .L80136A28
	 addiu   $v0, $zero, -0x1
	j       .L80136A40
	 sh      $t0, 0x16C($t1)
.L80136A28:
	addiu   $a1, $a1, 0x4
	addiu   $a2, $a2, 0x1
	slti    $v0, $a2, 0x200
	bnez    $v0, .L80136A08
	 addiu   $a0, $a0, 0x4
	addu    $v0, $zero, $zero
.L80136A40:
	lw      $ra, 0x18($sp)
	nop
	jr      $ra
	 addiu   $sp, $sp, 0x20
.end	Boot_CheckLibCrypt_80136920
