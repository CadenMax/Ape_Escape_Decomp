// libc.h: the Psy-Q C library functions the game calls (memset / memcpy / bzero, the string functions,
// printf / sprintf, rand, abs, exit), with the prototypes of Psy-Q's MEMORY.H, STRINGS.H, STDIO.H, STDLIB.H,
// RAND.H and ABS.H (~/ape-tools/psyq/v45/INCLUDE). memset, memcpy, strcpy, strcmp, strlen and exit are
// declared there without a prototype, and so they are here. Keep this header C89 and GCC 2.7.2-clean, like
// ctx.h.
#ifndef LIBC_H
#define LIBC_H

// Functions, with Sony's prototypes (MINI3 links Psy-Q 4.1, whose headers declare them the same way), for the
// ones the game calls. A file whose shipped code calls one with another type declares it itself, and its
// prototype here is wrapped in #ifndef DECLARES_<name> (docs/naming.md, Code style).
#ifndef DECLARES_memcpy
void *memcpy(); // no prototype in Sony's header either
#endif
#ifndef DECLARES_memset
void *memset(); // no prototype in Sony's header either
#endif
#ifndef DECLARES_bcopy
void *bcopy(u8 *, u8 *, int);
#endif
#ifndef DECLARES_bzero
void *bzero(u8 *, int);
#endif
#ifndef DECLARES_printf
int printf(char *fmt, ...);
#endif
int sprintf(char *buffer, char *fmt, ...);
void puts(char *);
#ifndef DECLARES_exit
void exit(); // no prototype in Sony's header either
#endif
int abs(int);
int rand(void);
void srand(u32);
#ifndef DECLARES_strcat
char *strcat(char *, char *);
#endif
#ifndef DECLARES_strcmp
int strcmp(); // no prototype in Sony's header either
#endif
#ifndef DECLARES_strncmp
int strncmp(char *, char *, int);
#endif
#ifndef DECLARES_strcpy
char *strcpy(); // no prototype in Sony's header either
#endif
#ifndef DECLARES_strncpy
char *strncpy(char *, char *, int);
#endif
#ifndef DECLARES_strlen
int strlen(); // no prototype in Sony's header either
#endif

#endif // LIBC_H
