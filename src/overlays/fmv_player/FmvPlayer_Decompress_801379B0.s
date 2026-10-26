/*
 * BNS overlay 0CF000: the FMV player's LZ decompressor.
 *
 * Handwritten assembly: it reads literal and match bytes with unpaired
 * lwr / lwl partial loads (one lwr for a literal byte, a following lwl for
 * the 2- or 3-byte match header) and copies matches four bytes at a time
 * through unaligned lwr/lwl + swr/swl pairs; no compiler in the toolchain
 * emits an lwr without its lwl. Like tag24.h's OT link, the original may
 * have been C around a hand-written macro; it stays assembly here.
 *
 * Arguments: a0 = destination, a1 = source, a2 = bytes to produce; returns
 * the destination. A flag byte gives eight flags, low bit first: 0 = copy
 * one literal byte; 1 = a match, a length byte L and a distance byte
 * (with its top bit set, 15 bits over two bytes), copying L + 3 bytes from
 * distance + 1 back. FmvPlayer_DecodeVlc_80137720 (fmv_vlc.c) calls it to unpack
 * the first code of every block, stored as two byte planes. Its object's
 * data, the VLC lookup table at 0x80137AB0, follows it. The disassembly carried it as data words until
 * 2026-10-24 (docs/hidden-code.md). Listed in tools/handwritten_asm.json.
 */

.set noreorder
.set noat

.text
.globl	FmvPlayer_Decompress_801379B0
.ent	FmvPlayer_Decompress_801379B0
FmvPlayer_Decompress_801379B0:
	addu    $t2, $a0, $zero
	addu    $t3, $zero, $zero
	blez    $a2, .L80137A9C
	 addu    $t4, $zero, $zero
.L801379C0:
	bnez    $t4, .L801379D0
	 sra     $t3, $t3, 1
	lbu     $t3, 0x0($a1)
	addiu   $a1, $a1, 0x1
.L801379D0:
	lwr     $a3, 0x0($a1)
	andi    $v0, $t3, 0x1
	bnez    $v0, .L801379F0
	 addiu   $a1, $a1, 0x1
	sb      $a3, 0x0($t2)
	addiu   $t2, $t2, 0x1
	j       .L80137A90
	 addiu   $a2, $a2, -0x1
.L801379F0:
	lwl     $a3, 0x2($a1)
	addiu   $a1, $a1, 0x1
	andi    $t0, $a3, 0xFF
	srl     $v1, $a3, 8
	andi    $v0, $v1, 0x80
	beqz    $v0, .L80137A20
	 andi    $v1, $v1, 0x7F
	sll     $v1, $v1, 8
	srl     $v0, $a3, 16
	andi    $v0, $v0, 0xFF
	or      $v1, $v1, $v0
	addiu   $a1, $a1, 0x1
.L80137A20:
	addiu   $t0, $t0, 0x3
	subu    $a2, $a2, $t0
	bgez    $a2, .L80137A34
	 addiu   $v1, $v1, 0x1
	addu    $t0, $t0, $a2
.L80137A34:
	slti    $v0, $v1, 0x4
	bnez    $v0, .L80137A70
	 subu    $t1, $t2, $v1
	slti    $v0, $t0, 0x4
	bnez    $v0, .L80137A70
	 nop     
.L80137A4C:
	lwr     $a3, 0x0($t1)
	lwl     $a3, 0x3($t1)
	addiu   $t0, $t0, -0x4
	swr     $a3, 0x0($t2)
	swl     $a3, 0x3($t2)
	addiu   $t1, $t1, 0x4
	slti    $v0, $t0, 0x4
	beqz    $v0, .L80137A4C
	 addiu   $t2, $t2, 0x4
.L80137A70:
	beqz    $t0, .L80137A94
	 addiu   $v0, $t4, 0x1
.L80137A78:
	addiu   $t0, $t0, -0x1
	lbu     $v0, 0x0($t1)
	addiu   $t1, $t1, 0x1
	sb      $v0, 0x0($t2)
	bnez    $t0, .L80137A78
	 addiu   $t2, $t2, 0x1
.L80137A90:
	addiu   $v0, $t4, 0x1
.L80137A94:
	bgtz    $a2, .L801379C0
	 andi    $t4, $v0, 0x7
.L80137A9C:
	jr      $ra
	 addu    $v0, $a0, $zero
.end	FmvPlayer_Decompress_801379B0
