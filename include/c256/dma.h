#ifndef __DMA_H__
#define __DMA_H__

#include <stdint.h>

// ----------------------------------------------------------------------
//
// System DMA controller ($AF:0420..$AF:0430)
//
// ----------------------------------------------------------------------

typedef struct sdma {
  uint8_t control;           // $AF:0420: SDMA_CTRL_REG0
  uint8_t control1;          // $AF:0421: SDMA_CTRL_REG1 (IO transfer config)
  void __far24 *src;         // $AF:0422..$AF:0424: Source address ($00:0000..$3F:FFFF)
  void __far24 *dst;         // $AF:0425..$AF:0427: Destination address ($00:0000..$3F:FFFF)
  union {
    uint32_t size;           // $AF:0428..$AF:042B: 1-D transfer size (max 0x400000)
    struct {
      uint16_t width;        // $AF:0428..$AF:0429: 2-D X size (max 65535)
      uint16_t height;       // $AF:042A..$AF:042B: 2-D Y size (max 65535)
    };
  };
  uint16_t src_stride;       // $AF:042C..$AF:042D: 2-D source stride (even)
  uint16_t dst_stride;       // $AF:042E..$AF:042F: 2-D destination stride (even)
  union {
    uint8_t status;          // $AF:0430 (read): SDMA_STATUS_REG
    uint8_t fill;            // $AF:0430 (write): SDMA_BYTE_2_WRITE
  };
} sdma_t;

// SDMA_CTRL_REG0 field bits
#define SDMA_CTRL0_Enable         0x01
#define SDMA_CTRL0_1D_2D          0x02  // 0 - 1D (linear) transfer
                                        // 1 - 2D (block) transfer
#define SDMA_CTRL0_TRF_Fill       0x04  // 0 - transfer src -> dst
                                        // 1 - Fill Destination with "fill" byte
#define SDMA_CTRL0_Int_Enable     0x08  // 1 - Enable interrupt when transfer completes
#define SDMA_CTRL0_SysRAM_Src     0x10  // 1 - Source is System RAM
#define SDMA_CTRL0_SysRAM_Dst     0x20  // 1 - Destination is System RAM

// SDMA_CTRL_REG0[5:4] transfer direction
#define SDMA_XFER_SRAM2SRAM       0x00  // SRAM -> SRAM
#define SDMA_XFER_SRAM2VRAM       0x10  // SRAM -> VRAM (requires VDMA initialized too)
#define SDMA_XFER_VRAM2SRAM       0x20  // VRAM -> SRAM (requires VDMA initialized too)
#define SDMA_XFER_SRAMIO          0x30  // SRAM <-> IO (see SDMA_CTRL_REG1)

#define SDMA_CTLR0_RSVD           0x40  // Reserved
#define SDMA_CTRL0_Start_TRF      0x80  // 1 - Start transfer (must be cleared before next)

// SDMA_CTRL_REG1 field bits (IO transfer)
#define SDMA_CTRL1_IO_Src         0x01  // 1 - Source is an IO address
#define SDMA_CTRL1_IO_Src16       0x02  // 0 - 8-bit source / 1 - 16-bit source
#define SDMA_CTRL1_IO_Dst         0x04  // 1 - Destination is an IO address
#define SDMA_CTRL1_IO_Dst16       0x08  // 0 - 8-bit destination / 1 - 16-bit destination

// Status bit field definitions ($AF:0430 read)
#define SDMA_STAT_Size_Err        0x01  // Overall size is invalid
#define SDMA_STAT_Dst_Add_Err     0x02  // Destination address invalid
#define SDMA_STAT_Src_Add_Err     0x04  // Source address invalid
#define SDMA_STAT_TimeOut_Err     0x08  // Timeout during SRAM <-> VRAM transfer

// ----------------------------------------------------------------------
//
// DMA copy with 32-bit size (size_t is usually 16-bit)
//
// ----------------------------------------------------------------------

extern void *memcpy_dma(void *dest, const void *src, uint32_t n);
extern void *memset_dma(void *s, int c, uint32_t n);

#if defined(__CALYPSI_TARGET_65816__) && defined(__CALYPSI_DATA_MODEL_SMALL__)
#define vram_copy __memcpy__far
#define vram_fill __memset__far
#else
#define vram_copy memcpy
#define vram_fill memset
#endif

#endif // __DMA_H__
