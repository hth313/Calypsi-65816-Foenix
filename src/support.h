#ifndef __C256_SUPPORT_H__
#define __C256_SUPPORT_H__

#if defined(__CALYPSI_TARGET_SYSTEM_C256__)

#include <stdint.h>
#include <c256.h>

extern void DMA_wait_delay(void);

inline void wait_for_VDMA_to_finish(void) {
  while ((VDMA.status & VDMA_STAT_VDMA_IPS))
    ;
  VDMA.control = 0;
}

#endif // __CALYPSI_TARGET_SYSTEM_C256__
#endif // __C256_SUPPORT_H__
