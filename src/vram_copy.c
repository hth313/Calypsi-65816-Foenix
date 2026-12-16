// Provide alternative memcpy() that makes use of VDMA if appropriate.
#if defined(__CALYPSI_TARGET_SYSTEM_C256__)

#include <stdlib.h>
#include <string.h>
#include <foenix.h>
#include "support.h"

#if defined(__CALYPSI_TARGET_65816__) && defined(__CALYPSI_DATA_MODEL_SMALL__)
__far void *__memcpy_far (void __far *dest, const __far void *src, size_t n) {
#else
void *memcpy (void *dest, const void *src, size_t n) {
#endif
  return memcpy_dma(dest, src, n);
}

#endif // __CALYPSI_TARGET_SYSTEM_C256__
