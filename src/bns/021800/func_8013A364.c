#include "ctx.h"
extern s32 func_8008DEFC(u8 *);
s32 func_8013A364(u8 *text) {
 s32 width = func_8008DEFC(text);
 u8 *last = 0;
 s32 next;
 while((next = *text)) {
  if(next == 13) last = text + 1;
  text++;
 }
 if(last) {
  next = func_8008DEFC(last);
  if(width < next) width = next;
 }
 return (384 - width) >> 1;
}
