#if defined(__CALYPSI_TARGET_SYSTEM_C256__)

#include <stdlib.h>
#include <string.h>
#include "c256.h"
#include "support.h"

void *memset_dma (void *s, int c, uint32_t n) {
  if (in_vram(s)) {

    // Enable VDMA
    VDMA.control = VDMA_CTRL_Enable | VDMA_CTRL_TRF_Fill;

    VDMA.dst = vicky_address(s);

    VDMA.fill = c;
    VDMA.size = n;

    // Start VDMA
    VDMA.control |= VDMA_CTRL_Start_TRF;

    // When started, the 65816 is held, but it takes a few cycles.
    // Provide a short delay to ensure that we do not execute too far
    // before the transfer actually starts. Call a delay subroutine for
    // this.
    DMA_wait_delay();

    wait_for_VDMA_to_finish();

    VDMA.control = 0;

  } else {

    // Enable SDMA
    SDMA.control = SDMA_CTRL0_Enable | SDMA_XFER_SRAM2SRAM | SDMA_CTRL0_TRF_Fill;

    SDMA.dst = s;

    SDMA.fill = c;
    SDMA.size = n;

    // Start SDMA
    SDMA.control |= SDMA_CTRL0_Start_TRF;

    // When started, the 65816 is held, but it takes a few cycles.
    // Provide a short delay to ensure that we do not execute too far
    // before the transfer actually starts. Call a delay subroutine for
    // this.
    DMA_wait_delay();

    // As the CPU is stopped during DMA, when we resume it will
    // be done, now disable the DMA.
    SDMA.control = 0;
  }
  return s;
}

#endif // __CALYPSI_TARGET_SYSTEM_C256__
