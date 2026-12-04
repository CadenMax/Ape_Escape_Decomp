/*
 * crt0 entry point of SCES_015.64 (the PS-EXE initial PC).
 *
 * Handwritten assembly, not compiler output: it clears .bss word by word with
 * an `addi`/`sltu $at` loop, sets up $sp, $gp and $fp, then jumps to the
 * game's main (Game_Main_8005BDE0). Listed in tools/data/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	Crt0_Start_800A3740
.ent	Crt0_Start_800A3740
Crt0_Start_800A3740:
	lui     $t0, %hi(D_800B4D20_bssStart)
	addiu   $t0, $t0, %lo(D_800B4D20_bssStart)
	lui     $t1, %hi(D_800F76CC_bssEnd)
	addiu   $t1, $t1, %lo(D_800F76CC_bssEnd)
.L800A3750:
	sw      $zero, 0x0($t0)
	addi    $t0, $t0, 0x4
	sltu    $at, $t0, $t1
	bnez    $at, .L800A3750
	 nop
	lui     $sp, (0x80200000 >> 16)
	lui     $gp, (0x800C0000 >> 16)
	addiu   $gp, $gp, -0x32E0
	addu    $fp, $sp, $zero
	nop
	j       Game_Main_8005BDE0
	 nop
.end	Crt0_Start_800A3740
