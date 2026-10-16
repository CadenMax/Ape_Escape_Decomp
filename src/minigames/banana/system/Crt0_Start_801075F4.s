/*
 * crt0 entry point of MINI3.EXE (the overlay's initial PC).
 *
 * Handwritten assembly, not compiler output: it clears .bss with a raw
 * `sltu $at` compare loop, loads the overlay's own $gp, then jumps to main()
 * at 0x80100DB8 (code inside the data block before the first split function;
 * it starts with main's 0x8820-byte frame setup). Listed in
 * tools/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	Crt0_Start_801075F4
.ent	Crt0_Start_801075F4
Crt0_Start_801075F4:
	lui     $v0, %hi(D_80118CF0_bssStart)
	addiu   $v0, $v0, %lo(D_80118CF0_bssStart)
	lui     $v1, %hi(D_8011CD88_bssEnd)
	addiu   $v1, $v1, %lo(D_8011CD88_bssEnd)
.L80107604:
	sw      $zero, 0x0($v0)
	addiu   $v0, $v0, 0x4
	sltu    $at, $v0, $v1
	bnez    $at, .L80107604
	 nop
	lui     $gp, %hi(D_80118CA8_gp)
	addiu   $gp, $gp, %lo(D_80118CA8_gp)
	j       .L80100DB8
	 nop
.end	Crt0_Start_801075F4
