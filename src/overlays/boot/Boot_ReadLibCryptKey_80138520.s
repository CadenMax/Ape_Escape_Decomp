/*
 * BNS overlay 007000: COP0 breakpoint-register routine.
 *
 * Handwritten assembly: it installs handlers through func_800241E8 and reads
 * and writes the debug registers directly (mfc0/mtc0 on $3 BPC, $5 BDA and
 * $9 BDAM). T_8013xxxx are its alternate entry points; the D_ names at the
 * same addresses are those entries taken as data. Listed in
 * tools/data/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	Boot_ReadLibCryptKey_80138520
.ent	Boot_ReadLibCryptKey_80138520
Boot_ReadLibCryptKey_80138520:
	sw      $ra, 0x0($sp)
	ori     $a0, $zero, 0x1
	move    $a1, $zero
	jal     func_8002431C
	 move    $a2, $zero
	lw      $ra, 0x0($sp)
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	sw      $zero, 0x0($a0)
.L80138544:
	lui     $a0, %hi(D_800A6D9C_CD_cbready)
	addiu   $a0, $a0, %lo(D_800A6D9C_CD_cbready)
	lui     $a1, %hi(D_80138568)
	addiu   $a1, $a1, %lo(D_80138568)
	sw      $a1, 0x0($a0)
	ori     $a0, $zero, 0x1B
	mfc0    $a1, $9
	j       func_800241E8
	 nop
.globl	T_80138568
T_80138568:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	lui     $a1, %hi(D_801385D4)
	addiu   $a1, $a1, %lo(D_801385D4)
	sw      $a1, 0x0($a0)
	ori     $a0, $zero, 0x11
	move    $a1, $zero
	j       func_800241E8
	 nop
.globl	T_8013858C
T_8013858C:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	lui     $a1, %hi(D_80138654)
	addiu   $a1, $a1, %lo(D_80138654)
	sw      $a1, 0x0($a0)
	ori     $a0, $zero, 0x11
	move    $a1, $zero
	j       func_800241E8
	 nop
.globl	T_801385B0
T_801385B0:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	lui     $a1, %hi(D_801386C0)
	addiu   $a1, $a1, %lo(D_801386C0)
	sw      $a1, 0x0($a0)
	ori     $a0, $zero, 0x11
	move    $a1, $zero
	j       func_800241E8
	 nop
.globl	T_801385D4
T_801385D4:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	sw      $zero, 0x0($a0)
	mfc0    $a0, $9
	lw      $a2, 0x4($a1)
	sw      $zero, 0x4($a1)
	lw      $a1, 0x0($a0)
	srl     $at, $a2, 8
	sll     $at, $at, 24
	sll     $a3, $a1, 24
	lui     $a0, %hi(.L80138544)
	addiu   $a0, $a0, %lo(.L80138544)
	sub     $at, $at, $a3
	bgtz    $at, .L80138640
	 srl     $at, $a2, 16
	sll     $at, $at, 24
	srl     $a3, $a1, 8
	sll     $a3, $a3, 24
	sub     $at, $at, $a3
	bgtz    $at, .L80138640
	 srl     $at, $a2, 24
	srl     $a3, $a1, 24
	sub     $at, $at, $a3
	bgez    $at, .L80138640
	 nop
	lui     $a0, %hi(T_8013858C)
	addiu   $a0, $a0, %lo(T_8013858C)
.L80138640:
	lui     $a1, %hi(D_800A6D9C_CD_cbready)
	addiu   $a1, $a1, %lo(D_800A6D9C_CD_cbready)
	sw      $a0, 0x0($a1)
.L8013864C:
	jr      $ra
	 nop
.globl	T_80138654
T_80138654:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	sw      $zero, 0x0($a0)
	mfc0    $a0, $9
	lw      $a2, 0x4($a1)
	lw      $a1, 0x0($a0)
	srl     $a2, $a2, 24
	srl     $a1, $a1, 24
	sub     $a2, $a2, $a1
	bltz    $a2, .L8013864C
	 nop
	mfc0    $a1, $3
	beqz    $a2, .L80138690
	 lui     $a2, (0x1F000001 >> 16)
	ori     $a2, $a2, (0x1F000001 & 0xFFFF)
.L80138690:
	sll     $a1, $a1, 16
	srl     $a1, $a1, 15
	or      $a1, $a1, $a2
	mtc0    $a1, $3
	nop
	lui     $a0, %hi(T_801385B0)
	addiu   $a0, $a0, %lo(T_801385B0)
	lui     $a1, %hi(D_800A6D9C_CD_cbready)
	addiu   $a1, $a1, %lo(D_800A6D9C_CD_cbready)
	sw      $a0, 0x0($a1)
	jr      $ra
	 nop
.globl	T_801386C0
T_801386C0:
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	sw      $zero, 0x0($a0)
	mfc0    $a0, $9
	lw      $a2, 0x4($a1)
	lw      $a1, 0x0($a0)
	srl     $a2, $a2, 24
	srl     $a1, $a1, 24
	andi    $at, $a1, 0xF
	addi    $at, $at, -0x5
	bltz    $at, .L801386F4
	 addi    $a1, $a1, 0x5
	addi    $a1, $a1, 0x6
.L801386F4:
	sub     $a2, $a2, $a1
	bltz    $a2, .L8013864C
	 addi    $a0, $a0, 0x4
	mfc0    $a1, $3
	beqz    $a2, .L80138710
	 addi    $a2, $zero, -0x2
	addi    $a2, $zero, -0x1
.L80138710:
	mtc0    $a0, $9
	and     $a1, $a1, $a2
	mtc0    $a1, $3
	nop
	mfc0    $a2, $5
	nop
	addi    $a2, $a2, 0x1
	andi    $a2, $a2, 0xF
	mtc0    $a2, $5
	nop
	bnez    $a2, .L80138544
	 nop
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	lui     $a1, %hi(D_80138770)
	addiu   $a1, $a1, %lo(D_80138770)
	sw      $a1, 0x0($a0)
	lui     $a0, %hi(D_800A6D9C_CD_cbready)
	addiu   $a0, $a0, %lo(D_800A6D9C_CD_cbready)
	sw      $zero, 0x0($a0)
	ori     $a0, $zero, 0x1A
	move    $a1, $zero
	j       func_800241E8
	 nop
.globl	T_80138770
T_80138770:
	lb      $a3, 0x0($a1)
	lui     $a0, %hi(D_800A6D98_CD_cbsync)
	addiu   $a0, $a0, %lo(D_800A6D98_CD_cbsync)
	sw      $zero, 0x0($a0)
	mfc0    $a2, $3
	lb      $a0, 0x4($a1)
	andi    $at, $a2, 0xFFFF
	bnez    $at, .L801387B0
	 andi    $a3, $a3, 0x2
	beqz    $a3, .L801387B0
	 addi    $a0, $a0, -0x53
	bnez    $a0, .L801387B0
	 nop
	lb      $a0, 0x7($a1)
	lui     $a2, (0x1F000000 >> 16)
	or      $a2, $a0, $a2
.L801387B0:
	mtc0    $a2, $3
	jr      $ra
.end	Boot_ReadLibCryptKey_80138520
