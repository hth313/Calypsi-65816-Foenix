#if defined(__CALYPSI_TARGET_SYSTEM_C256__)

#include <stdlib.h>
#include <string.h>
#include <c256.h>
#include "support.h"

void *memcpy_dma (void *dest, const void *src, uint32_t n) {
  if (in_vram(dest)) {

    // Enable DMA and VDMA
    VDMA.control = VDMA_CTRL_Enable | VDMA_CTRL_SysRAM_Src;
    SDMA.control = SDMA_CTRL0_Enable | SDMA_XFER_SRAM2VRAM;

    SDMA.src = (void __far24 *)src;
    VDMA.dst = vicky_address(dest);

    SDMA.size = n;
    VDMA.size = n;

    // Start VDMA
    VDMA.control |= VDMA_CTRL_Start_TRF;
    // Start system DMA
    SDMA.control |= SDMA_CTRL0_Start_TRF;

    // When started, the 65816 is held, but it takes a few cycles.
    // Provide a short delay to ensure that we do not execute too far
    // before the transfer actually starts. Call a delay subroutine for
    // this.
    DMA_wait_delay();

    SDMA.control = 0;

    wait_for_VDMA_to_finish();

    VDMA.control = 0;

  } else {

    // Enable SDMA
    SDMA.control = SDMA_CTRL0_Enable | SDMA_XFER_SRAM2SRAM;

    SDMA.src = (void __far24 *)src;
    SDMA.dst = dest;

    SDMA.size = n;

    // Start system DMA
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
  return dest;
}

#endif // __CALYPSI_TARGET_SYSTEM_C256__
