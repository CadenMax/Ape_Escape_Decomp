// gte_extra.h — a few GTE control-register accessors NOT present in the vendored
// inline_n.h / inline_x.h (PSYQ SDK's own full C library, libgte.c, sets these through
// a higher-level init routine rather than a raw inline macro). These are NOT from Sony's
// SDK — written locally in the same style, only for registers this project actually
// touches. Added 2026-07-09.
//

//  ZSF4 (Z scale factor 4) and ZSF3 (Z scale factor 3) — used alongside AVSZ4/AVSZ3 for
// depth averaging. Control reg numbers per the standard GTE layout (ctc2 rt, $30 / $29).
#define gte_SetZScaleFactor4( r0 ) __asm__ volatile ( \
        "ctc2   %0, $30"                              \
        :                                             \
        : "r"( r0 ) )

#define gte_SetZScaleFactor3( r0 ) __asm__ volatile ( \
        "ctc2   %0, $29"                              \
        :                                             \
        : "r"( r0 ) )

//  Plain register read of OTZ (average Z result, GTE data reg 7) into a C variable — the
// vendored headers only provide gte_stotz() (store straight to memory via swc2), not a
// read into a general-purpose register.
#define gte_ReadOtz( r0 ) __asm__ volatile ( \
        "mfc2   %0, $7"                      \
        : "=r"( r0 ) )

//  IR1-IR3 (data regs 9-11) written from a general-purpose register, and MAC1-MAC3
// (data regs 25-27) read back into one. The vendored headers cover this pair of
// transfers only through memory -- gte_ldsv()/gte_stsv() take a POINTER and go via
// lwc2/swc2 with $12-$14 as scratch -- and inline_x.h's register-taking family stops
// at VXY0..VZ2 (data regs 0-5). Game code that hands the GTE values already in
// registers therefore had no macro to compile to `mtc2 a0, $9`, and a decompile of it
// could only spill to the stack and emit lwc2/swc2 instead: a 13-function batch of
// GTE code failed 13/13 that way on 2026-09-08 before these existed. Added then.
#define gte_ldir1( r0 ) __asm__ volatile ( \
        "mtc2   %0, $9"                    \
        :                                  \
        : "r"( r0 ) )

#define gte_ldir2( r0 ) __asm__ volatile ( \
        "mtc2   %0, $10"                   \
        :                                  \
        : "r"( r0 ) )

#define gte_ldir3( r0 ) __asm__ volatile ( \
        "mtc2   %0, $11"                   \
        :                                  \
        : "r"( r0 ) )

#define gte_ReadMac1( r0 ) __asm__ volatile ( \
        "mfc2   %0, $25"                      \
        : "=r"( r0 ) )

#define gte_ReadMac2( r0 ) __asm__ volatile ( \
        "mfc2   %0, $26"                      \
        : "=r"( r0 ) )

#define gte_ReadMac3( r0 ) __asm__ volatile ( \
        "mfc2   %0, $27"                      \
        : "=r"( r0 ) )

//  The three-at-once forms, which is how game code actually uses them: the GTE needs a
// hazard nop BETWEEN consecutive IR writes (one macro per register cannot express that
// without also emitting a trailing nop the original does not have), and reading MAC1-3
// as one asm block lets the register allocator put all three results back in the
// argument registers the way the original does.
//
// Reading MAC1-3 usually needs the results pinned with register variables --
//
//     register s32 mac1 asm("$4");
//     register s32 mac2 asm("$5");
//     register s32 mac3 asm("$6");
//     gte_ldirv(x, y, z); gte_sqr0(); gte_stmacv(mac1, mac2, mac3);
//
// because a plain "=r" lets GCC pick $2/$3 for the first two results, while the
// original keeps all three in the argument registers the inputs just vacated.
// Vec_Length_80046638 is the worked example: identical structure, and only the pinning
// makes it byte-identical.
#define gte_ldirv( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                           \
        "nop;"                                     \
        "mtc2   %1, $10;"                          \
        "nop;"                                     \
        "mtc2   %2, $11"                           \
        :                                          \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_stmacv( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $25;"                           \
        "mfc2   %1, $26;"                           \
        "mfc2   %2, $27"                            \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

//  SZ3 (data reg 19) and SXY2 (data reg 14) read into a general-purpose register after
// an rtps: the vendored headers only store them to memory (gte_stsz3 / gte_stsxy2).
// MINI2's Boxing_DrawParticle_8010C1C8 sizes a billboard from them (2026-09-16).
#define gte_ReadSZ3( r0 ) __asm__ volatile ( \
        "mfc2   %0, $19"                     \
        : "=r"( r0 ) )

// The same read with the destination also named as an input ("0"), which keeps
// the variable live around the loop it sits in. MINI1's Ski_DrawTerrainLod4_8010C6D0 needs the
// register pressure that creates (z pinned in $a2, the height-map base pushed
// to $s0); the plain form lets z take $v0 and shifts every register after it.
#define gte_ReadSZ3_io( r0 ) __asm__ volatile ( \
        "mfc2   %0, $19"                        \
        : "=r"( r0 ) : "0"( r0 ) )

#define gte_ReadSXY2( r0 ) __asm__ volatile ( \
        "mfc2   %0, $14"                      \
        : "=r"( r0 ) )

//  Both rtps results at once, with the trailing hazard nop the original carries
// before the first use (MINI2 Boxing_DrawParticle_8010C1C8).
#define gte_ReadSZ3SXY2( r0, r1 ) __asm__ volatile ( \
        "mfc2   %0, $19;"                            \
        "mfc2   %1, $14;"                            \
        "nop"                                        \
        : "=r"( r0 ), "=r"( r1 ) )

//  Memory-operand forms of gte_ldv0 / gte_stsxy. inline_n.h's versions take the
// pointer in a register and always emit a 0 offset, so the compiler has to
// materialise the element address first; the original folds it into the
// instruction (`lwc2 $0, 0x20(s0)`, `swc2 $14, 0xA(a2)` -- bns.0C4800's
// 80139AB4 / 801398C8 / 8013B96C / 8013D07C, 2026-09-23). Written locally in
// the same style, not from Sony's SDK. r0 is an SVECTOR * (ldv0) or any
// pointer to the 32-bit SXY destination (stsxy).
#define gte_ldv0_m( r0 ) __asm__ volatile (                     \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ) )

#define gte_stsxy_m( r0 ) __asm__ volatile (                    \
        "swc2   $14, %0"                                        \
        : "=m"( *(long *)(r0) ) )


//  ---------------------------------------------------------------------------
// Promoted 2026-09-24 from the matched files that defined them locally (hand
// matches of 2026-09-22/23). Each is copied VERBATIM from its first definer and
// wrapped in #ifndef: those files still carry their own #define after ctx.h,
// and a token-identical redefinition is silent, so they are left untouched.
// Written locally in the vendored headers' style, not from Sony's SDK.
// -------------------------------------------------------------------------

//  Rotation matrix loaded one control register at a time (ctc2 $0-$4): the vendored
// gte_SetRotMatrix takes a MATRIX * and goes through memory; bns.0C4800 GalaxyMonkey_SetSpreadRotation_80139880
// builds the packed words in registers.
#ifndef gte_ldR11R12
#define gte_ldR11R12( r0 ) __asm__ volatile ( \
        "ctc2   %0, $0"                       \
        :                                     \
        : "r"( r0 ) )
#endif
#ifndef gte_ldR13R21
#define gte_ldR13R21( r0 ) __asm__ volatile ( \
        "ctc2   %0, $1"                       \
        :                                     \
        : "r"( r0 ) )
#endif
#ifndef gte_ldR22R23
#define gte_ldR22R23( r0 ) __asm__ volatile ( \
        "ctc2   %0, $2"                       \
        :                                     \
        : "r"( r0 ) )
#endif
#ifndef gte_ldR31R32
#define gte_ldR31R32( r0 ) __asm__ volatile ( \
        "ctc2   %0, $3"                       \
        :                                     \
        : "r"( r0 ) )
#endif
#ifndef gte_ldR33
#define gte_ldR33( r0 ) __asm__ volatile ( \
        "ctc2   %0, $4"                    \
        :                                  \
        : "r"( r0 ) )
#endif

// Far colour (ctc2 $21-$23) from registers, one component each (main Model_EmitPrims_800180D8).
#ifndef gte_ldRFC
#define gte_ldRFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $21"                    \
        :                                   \
        : "r"( r0 ) )
#endif
#ifndef gte_ldGFC
#define gte_ldGFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $22"                    \
        :                                   \
        : "r"( r0 ) )
#endif
#ifndef gte_ldBFC
#define gte_ldBFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $23"                    \
        :                                   \
        : "r"( r0 ) )
#endif

//  Register reads with no vendored equivalent: LZCR (data reg 31, main Math_Sqrt_800465A4)
// and H, the projection-plane distance (control reg 26, main Model_DrawScreen_800207D4; the
// vendored gte_ReadGeomScreen stores through a pointer).
#ifndef gte_ReadLzcr
#define gte_ReadLzcr( r0 ) __asm__ volatile ( \
        "mfc2   %0, $31"                      \
        : "=r"( r0 ) )
#endif
#ifndef gte_ReadGeomScreen_r
#define gte_ReadGeomScreen_r( r0 ) __asm__ volatile ( \
        "cfc2   %0, $26"                              \
        : "=r"( r0 ) )
#endif

//  Memory-operand vertex loads and SXY stores, the same idea as gte_ldv0_m /
// gte_stsxy_m above: the offset is folded into lwc2/swc2 instead of materialising
// the element address (main Shadow_Draw_8001F624, Trail_Draw_8001F974).
#ifndef gte_ldv2_m
#define gte_ldv2_m( r0 ) __asm__ volatile (                     \
        "lwc2   $4, %0;"                                        \
        "lwc2   $5, %1"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ) )
#endif
#ifndef gte_ldv01_m
#define gte_ldv01_m( r0, r1 ) __asm__ volatile (                \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1;"                                        \
        "lwc2   $2, %2;"                                        \
        "lwc2   $3, %3"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ),                     \
          "m"( (r1)->vx ), "m"( (r1)->vz ) )
#endif
#ifndef gte_ldv3_m
#define gte_ldv3_m( r0, r1, r2 ) __asm__ volatile (             \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1;"                                        \
        "lwc2   $2, %2;"                                        \
        "lwc2   $3, %3;"                                        \
        "lwc2   $4, %4;"                                        \
        "lwc2   $5, %5"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ),                     \
          "m"( (r1)->vx ), "m"( (r1)->vz ),                     \
          "m"( (r2)->vx ), "m"( (r2)->vz ) )
#endif
#ifndef gte_stsxy3_m
#define gte_stsxy3_m( r0, r1, r2 ) __asm__ volatile (           \
        "swc2   $12, %0;"                                       \
        "swc2   $13, %1;"                                       \
        "swc2   $14, %2"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ),         \
          "=m"( *(long *)(r2) ) )
#endif
#ifndef gte_stsxy02_m
#define gte_stsxy02_m( r0, r1 ) __asm__ volatile (              \
        "swc2   $12, %0;"                                       \
        "swc2   $14, %1"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ) )
#endif
#ifndef gte_stsxy0_m
#define gte_stsxy0_m( r0 ) __asm__ volatile (                   \
        "swc2   $12, %0"                                        \
        : "=m"( *(long *)(r0) ) )
#endif
#ifndef gte_stsxy1_m
#define gte_stsxy1_m( r0 ) __asm__ volatile (                   \
        "swc2   $13, %0"                                        \
        : "=m"( *(long *)(r0) ) )
#endif

//  VXY0/1/2 from registers with the hazard nops between the writes, VZ0/1/2 from a
// 24-byte-stride vertex array, and SXY/SZ of all three stored interleaved into one
// record (main RoomModel_Project_8001610C, Model_ProjectRigid_800161E0).
#ifndef gte_ldVXY012
#define gte_ldVXY012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $0;"                              \
        "nop;"                                        \
        "mtc2   %1, $2;"                              \
        "nop;"                                        \
        "mtc2   %2, $4"                               \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#endif
#ifndef gte_ldVZ012r
#define gte_ldVZ012r( r0 ) __asm__ volatile ( \
        "lwc2   $1, 4( %0 );"                 \
        "lwc2   $3, 12( %0 );"                \
        "lwc2   $5, 20( %0 )"                 \
        :                                     \
        : "r"( r0 ) )
#endif
#ifndef gte_stsxysz3c
#define gte_stsxysz3c( r0 ) __asm__ volatile ( \
        "swc2   $12, 0( %0 );"                 \
        "swc2   $17, 4( %0 );"                 \
        "swc2   $13, 8( %0 );"                 \
        "swc2   $18, 12( %0 );"                \
        "swc2   $14, 16( %0 );"                \
        "swc2   $19, 20( %0 )"                 \
        :                                      \
        : "r"( r0 )                            \
        : "memory" )
#endif

//  bns.0C4800: V0 through $t0 with explicit load-delay nops (GalaxyMonkey_SpawnEnemyShot3Way_801395F8,
// GalaxyMonkey_SpawnPlayerShot3Way_801397CC -- the original loads with lw/mtc2, not lwc2), IR1-3 read into
// registers, and IR3/IR1/IR2 written in that order (GalaxyMonkey_CheckEnemyHits_8013A308).
#ifndef gte_ldv0_t0
#define gte_ldv0_t0( r0 ) __asm__ volatile ( \
        "lw     $8, %0;"                      \
        "nop;"                                \
        "mtc2   $8, $0;"                      \
        "lw     $8, %1;"                      \
        "nop;"                                \
        "mtc2   $8, $1"                       \
        :                                     \
        : "m"( (r0)->vx ), "m"( (r0)->vz )    \
        : "$8" )
#endif
#ifndef gte_stirv
#define gte_stirv( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $9;"                           \
        "mfc2   %1, $10;"                          \
        "mfc2   %2, $11"                           \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )
#endif
#ifndef gte_ldir312
#define gte_ldir312( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $11;"                           \
        "nop;"                                      \
        "mtc2   %1, $9;"                            \
        "nop;"                                      \
        "mtc2   %2, $10"                            \
        :                                           \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#endif

//  Defined by open drafts (not yet in src/) and promoted with the rest: IR1/IR2 from
// registers, MAC1/MAC2 read back, the RGB colour word (data reg 6) and IR0 (data reg
// 8, with the hazard nop in front) from registers.
#ifndef gte_ldir12
#define gte_ldir12( r0, r1 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                          \
        "nop;"                                    \
        "mtc2   %1, $10"                          \
        :                                         \
        : "r"( r0 ), "r"( r1 ) )
#endif
#ifndef gte_stmac12
#define gte_stmac12( r0, r1 ) __asm__ volatile ( \
        "mfc2   %0, $25;"                        \
        "mfc2   %1, $26"                         \
        : "=r"( r0 ), "=r"( r1 ) )
#endif
#ifndef gte_ldRGB
#define gte_ldRGB( r0 ) __asm__ volatile ( \
        "mtc2   %0, $6"                     \
        :                                   \
        : "r"( r0 ) )
#endif
#ifndef gte_lddp_n
#define gte_lddp_n( r0 ) __asm__ volatile ( \
        "nop;"                               \
        "mtc2   %0, $8"                      \
        :                                    \
        : "r"( r0 ) )
#endif
#ifndef gte_ldsxy012
#define gte_ldsxy012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                             \
        "nop;"                                        \
        "mtc2   %1, $13;"                             \
        "nop;"                                        \
        "mtc2   %2, $14"                              \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#endif
#ifndef gte_ldsz1_m
#define gte_ldsz1_m( r0 ) __asm__ volatile ( "lwc2   $17, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_ldsz2_m
#define gte_ldsz2_m( r0 ) __asm__ volatile ( "lwc2   $18, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_ldsz3_m
#define gte_ldsz3_m( r0 ) __asm__ volatile ( "lwc2   $19, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_ldrgb_m
#define gte_ldrgb_m( r0 ) __asm__ volatile ( "lwc2   $6, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_stotz_m
#define gte_stotz_m( r0 ) __asm__ volatile ( "swc2   $7, %0" : "=m"( *(r0) ) )
#endif
#ifndef gte_strgb_m
#define gte_strgb_m( r0 ) __asm__ volatile ( "swc2   $22, %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_stsxy1_mm
#define gte_stsxy1_mm( r0 ) __asm__ volatile ( "swc2   $13, %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_stsxy2_mm
#define gte_stsxy2_mm( r0 ) __asm__ volatile ( "swc2   $14, %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_ReadSZ123
#define gte_ReadSZ123( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $17;"                              \
        "mfc2   %1, $18;"                              \
        "mfc2   %2, $19"                               \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )
#endif
#ifndef gte_ReadSZ1
#define gte_ReadSZ1( r0 ) __asm__ ( "mfc2   %0, $17" : "=r"( r0 ) )
#endif
#ifndef gte_ReadSZ2
#define gte_ReadSZ2( r0 ) __asm__ ( "mfc2   %0, $18" : "=r"( r0 ) )
#endif
#ifndef gte_ReadSZ3r
#define gte_ReadSZ3r( r0 ) __asm__ ( "mfc2   %0, $19" : "=r"( r0 ) )
#endif
#ifndef gte_ldsz1r
#define gte_ldsz1r( r0 ) __asm__ volatile ( "mtc2   %0, $17" : : "r"( r0 ) )
#endif
#ifndef gte_ldsz2r
#define gte_ldsz2r( r0 ) __asm__ volatile ( "mtc2   %0, $18" : : "r"( r0 ) )
#endif
#ifndef gte_ldsz3r
#define gte_ldsz3r( r0 ) __asm__ volatile ( "mtc2   %0, $19" : : "r"( r0 ) )
#endif
#ifndef gte_stsxy3_mm
#define gte_stsxy3_mm( r0, r1, r2 ) __asm__ volatile ( "swc2   $12, %0; swc2   $13, %1; swc2   $14, %2" : "=m"( *(u32 *)(r0) ), "=m"( *(u32 *)(r1) ), "=m"( *(u32 *)(r2) ) )
#endif
#ifndef gte_ldsxy01r
#define gte_ldsxy01r( r0, r1 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                         \
        "nop;"                                    \
        "mtc2   %1, $13"                          \
        :                                         \
        : "r"( r0 ), "r"( r1 ) )
#endif
#ifndef gte_nclip_bm
#define gte_nclip_bm() __asm__ volatile ( "cop2 0x01400006;" : : : "memory" )
#endif
#ifndef gte_ldsxy2r
#define gte_ldsxy2r( r0 ) __asm__ volatile ( "mtc2   %0, $14" : : "r"( r0 ) )
#endif
#ifndef gte_ldsxy0_m
#define gte_ldsxy0_m( r0 ) __asm__ volatile ( "lwc2   $12, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_stopz_m
#define gte_stopz_m( r0 ) __asm__ volatile ( "swc2   $24, %0" : "=m"( *(r0) ) )
#endif
#ifndef gte_ldsz0_m
#define gte_ldsz0_m( r0 ) __asm__ volatile ( "lwc2   $16, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_stsxy3_f4x
#define gte_stsxy3_f4x( r0 ) __asm__ volatile ( \
        "swc2   $12, 20( %0 );"                   \
        "swc2   $13, 12( %0 );"                   \
        "swc2   $14, 16( %0 )"                    \
        :                                         \
        : "r"( r0 )                               \
        : "memory" )
#endif
#ifndef gte_stsxy_mm
#define gte_stsxy_mm( n, r0 ) __asm__ volatile ( "swc2   $" #n ", %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_ldrgb0_m
#define gte_ldrgb0_m( r0 ) __asm__ volatile ( "lwc2   $20, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_ldrgb1_m
#define gte_ldrgb1_m( r0 ) __asm__ volatile ( "lwc2   $21, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_ldrgb2_m
#define gte_ldrgb2_m( r0 ) __asm__ volatile ( "lwc2   $22, %0" : : "m"( *(r0) ) )
#endif
#ifndef gte_strgbn_nmm
#define gte_strgbn_nmm( n, r0 ) __asm__ volatile ( "nop;swc2   $" #n ", %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_strgbn_mm
#define gte_strgbn_mm( n, r0 ) __asm__ volatile ( "swc2   $" #n ", %0" : "=m"( *(u32 *)(r0) ) )
#endif
#ifndef gte_ReadSZ4r
#define gte_ReadSZ4r( r0, r1, r2, r3 ) __asm__ volatile ( \
        "mfc2   %0, $16;"                              \
        "mfc2   %1, $17;"                              \
        "mfc2   %2, $18;"                              \
        "mfc2   %3, $19"                               \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ), "=r"( r3 ) )
#endif
#ifndef gte_ldszn_r
#define gte_ldszn_r( n, r0 ) __asm__ volatile ( "mtc2   %0, $" #n : : "r"( r0 ) )
#endif
#ifndef gte_stszn_r
#define gte_stszn_r( n, r0 ) __asm__ ( "mfc2   %0, $" #n : "=r"( r0 ) )
#endif
#ifndef avsz3_cpu
#define avsz3_cpu( p0, p1, p2, out ) __asm__ volatile ( \
        "lh     %1, 4(%1);"                          \
        "lh     %2, 4(%2);"                          \
        "lh     %3, 4(%3);"                          \
        "sra    %1, %1, 3;"                          \
        "sra    %2, %2, 4;"                          \
        "sra    %3, %3, 4;"                          \
        "add    %1, %1, %2;"                         \
        "add    %2, %1, %3;"                         \
        "sw     %2, %0"                              \
        : "=m"( out )                                \
        : "r"( p0 ), "r"( p1 ), "r"( p2 ) )
#endif
#ifndef avsz2_cpu
#define avsz2_cpu( p0, p1 ) __asm__ volatile ( \
        "lh     %0, 4(%0);"                    \
        "lh     %1, 4(%1);"                    \
        "sra    %0, %0, 4;"                    \
        "sra    %1, %1, 4"                     \
        :                                      \
        : "r"( p0 ), "r"( p1 ) )
#endif
#ifndef avsz4_cpu
#define avsz4_cpu( p0, p1, p2, p3, out ) __asm__ volatile ( \
        "lh     %3, 4(%3);"                              \
        "lh     %4, 4(%4);"                              \
        "sra    %3, %3, 4;"                              \
        "sra    %4, %4, 4;"                              \
        "add    %1, %1, %2;"                             \
        "add    %3, %3, %4;"                             \
        "add    %2, %1, %3;"                             \
        "sw     %2, %0"                                  \
        : "=m"( out )                                    \
        : "r"( p0 ), "r"( p1 ), "r"( p2 ), "r"( p3 ) )
#endif
#ifndef gte_ldsxy3_m
#define gte_ldsxy3_m( r0, r1, r2 ) __asm__ volatile ( \
        "lwc2   $12, %0;"                             \
        "lwc2   $13, %1;"                             \
        "lwc2   $14, %2"                              \
        :                                             \
        : "m"( *(r0) ), "m"( *(r1) ), "m"( *(r2) ) )
#endif
#ifndef gte_stsxy3_nmm
#define gte_stsxy3_nmm( r0, r1, r2 ) __asm__ volatile ( "nop; swc2   $12, %0; swc2   $13, %1; swc2   $14, %2" : "=m"( *(u32 *)(r0) ), "=m"( *(u32 *)(r1) ), "=m"( *(u32 *)(r2) ) )
#endif
#ifndef gte_ldL11L12
#define gte_ldL11L12( r0 ) __asm__ volatile ( "ctc2   %0, $8" : : "r"( r0 ) )
#endif
#ifndef gte_ldL31L32
#define gte_ldL31L32( r0 ) __asm__ volatile ( "ctc2   %0, $11" : : "r"( r0 ) )
#endif
#ifndef gte_ldsxy0_p
#define gte_ldsxy0_p( r0 ) __asm__ volatile ( "lwc2   $12, 0( %0 )" : : "r"( r0 ) )
#endif
#ifndef gte_ldIRGB
#define gte_ldIRGB( r0 ) __asm__ volatile ( \
        "mtc2   %0, $28"                    \
        :                                   \
        : "r"( r0 ) )
#endif
#ifndef gte_ReadOrgb
#define gte_ReadOrgb( r0 ) __asm__ volatile ( \
        "nop;"                                \
        "nop;"                                \
        "nop;"                                \
        "mfc2   %0, $29"                      \
        : "=r"( r0 ) )
#endif
#ifndef gte_strgb_r
#define gte_strgb_r( r0 ) __asm__ volatile ( \
        "swc2   $22, 0( %0 )"                \
        :                                    \
        : "r"( r0 ) )
#endif
#ifndef gas_fence
#define gas_fence() __asm__ volatile (".set noreorder\n\t.set reorder")
#endif
#ifndef gte_ldsxy3_n
#define gte_ldsxy3_n( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                             \
        "nop;"                                        \
        "mtc2   %2, $14;"                             \
        "nop;"                                        \
        "mtc2   %1, $13"                              \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#endif
#ifndef gte_stsxy3sz3_s8
#define gte_stsxy3sz3_s8( r0 ) __asm__ volatile ( \
        "swc2   $12, 0( %0 );"                 \
        "swc2   $13, 8( %0 );"                 \
        "swc2   $14, 16( %0 );"                \
        "swc2   $17, 4( %0 );"                 \
        "swc2   $18, 12( %0 );"                \
        "swc2   $19, 20( %0 )"                 \
        :                                      \
        : "r"( r0 )                            \
        : "memory" )
#endif
#ifndef ld_svzyx_m
#define ld_svzyx_m(q, a, b, c) __asm__ volatile ( \
        "lh     %0, %3;"                       \
        "lh     %1, %4;"                       \
        "lh     %2, %5"                        \
        : "=r"( a ), "=r"( b ), "=r"( c )      \
        : "m"( (q)->vz ), "m"( (q)->vy ), "m"( (q)->vx ) )
#endif
#ifndef gte_rtps_zst
#define gte_rtps_zst( r0, r1 ) __asm__ volatile (             \
        ".set noreorder;"                                     \
        "mfc2   $12, $19;"                                    \
        "nop;"                                                \
        "add    $12, $12, %1;"                                \
        "cop2 0x00180001;"                                    \
        "sltiu  $13, $12, 0xFFC;"                             \
        "bnez   $13, 1f;"                                     \
        "nop;"                                                \
        "slti   $13, $12, 0;"                                 \
        "addu   $12, $0, $0;"                                 \
        "bnez   $13, 1f;"                                     \
        "nop;"                                                \
        "lui    $12, 0xFFC;"                                  \
        "1:;"                                                 \
        "sh     $12, 0(%0);"                                  \
        ".set reorder"                                        \
        :                                                     \
        : "r"( r0 ), "ri"( r1 )                                \
        : "$12", "$13", "memory" )
#endif
#ifndef gte_rtps_nr
#define gte_rtps_nr() __asm__ volatile (    \
        ".set noreorder;"                   \
        "cop2 0x00180001;"                  \
        ".set reorder" )
#endif
#ifndef gte_rtps_nn
#define gte_rtps_nn() __asm__ volatile (    \
        ".set noreorder;"                   \
        "nop;"                              \
        "nop;"                              \
        "cop2 0x00180001;"                  \
        ".set reorder" )
#endif
#ifndef gte_stopz_io
#define gte_stopz_io(r0) __asm__ volatile ("mfc2 %0, $24" : : "r"(r0))
#endif
#ifndef gte_ldsxy3_nr
#define gte_ldsxy3_nr(r0, r1, r2) __asm__ volatile (".set noreorder; mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13; .set reorder" : : "r"(r0), "r"(r1), "r"(r2))
#endif
#ifndef gte_stsxy3_sz3
#define gte_stsxy3_sz3(r0, r1) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 8(%0); swc2 $14, 16(%0); swc2 $17, 0(%1); swc2 $18, 4(%1); swc2 $19, 8(%1)" : : "r"(r0), "r"(r1) : "memory")
#endif
#ifndef gte_stsxy3_s8
#define gte_stsxy3_s8( r0 ) __asm__ volatile ( \
        "swc2   $12, 0( %0 );"                 \
        "swc2   $13, 8( %0 );"                 \
        "swc2   $14, 16( %0 )"                 \
        :                                      \
        : "r"( r0 )                            \
        : "memory" )
#endif
#ifndef gte_stsz3_s8
#define gte_stsz3_s8( r0 ) __asm__ volatile ( \
        "swc2   $17, 0( %0 );"                \
        "swc2   $18, 8( %0 );"                \
        "swc2   $19, 16( %0 )"                \
        :                                     \
        : "r"( r0 )                           \
        : "memory" )
#endif
#ifndef gte_ldsxy3_s8
#define gte_ldsxy3_s8( r0 ) __asm__ volatile ( \
        "lwc2   $12, 0( %0 );"                 \
        "lwc2   $13, 8( %0 );"                 \
        "lwc2   $14, 16( %0 )"                 \
        :                                      \
        : "r"( r0 ) )
#endif
#ifndef gte_ldfc1
#define gte_ldfc1( r0 ) __asm__ volatile ( \
        "ctc2   %0, $21;"                 \
        "ctc2   %0, $22;"                 \
        "ctc2   %0, $23"                  \
        :                                 \
        : "r"( r0 ) )
#endif
#ifndef gte_SetTransVectorI
#define gte_SetTransVectorI( r0 ) __asm__ volatile (            \
        "lw     $12, 0( %0 );"                                  \
        "lw     $13, 4( %0 );"                                  \
        "ctc2   $12, $5;"                                       \
        "lw     $14, 8( %0 );"                                  \
        "ctc2   $13, $6;"                                       \
        "ctc2   $14, $7"                                        \
        :                                                       \
        : "r"( r0 )                                             \
        : "$12", "$13", "$14" )
//  LZCR (data reg 31), the leading-zero count of the value last written to LZCS ($30, gte_ldlzc), read
// into a general-purpose register. The vendored inline_n.h only stores it to memory (gte_stlzc). The FMV
// player's VLC decoder (bns.0CF000 FmvPlayer_DecodeVlc_80137720) counts a code's leading zeros this way
// (2026-10-24).
#define gte_ReadLzcr( r0 ) __asm__ volatile ( \
        "mfc2   %0, $31"                      \
        : "=r"( r0 ) )

#endif
