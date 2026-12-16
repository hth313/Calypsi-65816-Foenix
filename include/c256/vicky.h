#ifndef __VICKY_H__
#define __VICKY_H__

#include <stdint.h>

typedef uint8_t __far24 * vram_ptr;

#define in_vram(addr) ((((unsigned short)(((unsigned long)(addr)) >> 16)) & 0xff) >= 0xb0)

// ----------------------------------------------------------------------
//
// Tile map
//
// ----------------------------------------------------------------------

typedef struct tilemap {
  union {
    struct {
      uint8_t layer_enable : 1;
      uint8_t              : 5;
      uint8_t collision_on : 1;
    };
    uint8_t control;
  };
  vram_ptr data;
  uint16_t width;
  uint16_t height;
  uint16_t x;
  uint16_t y;
} tilemap_t;

// Bits for control register
#define TILE_Enable       0x01
#define TILE_Collision_On 0x40 /* Enable */

// ----------------------------------------------------------------------
//
// Tile sets
//
// ----------------------------------------------------------------------

typedef struct tileset {
  vram_ptr data;
  uint8_t config;
} tileset_t;

// Adjust video RAM address for Vicky. Video RAM starts at 0xb00000
// but Vicky sees that as address 0.
inline vram_ptr vicky_address (vram_ptr p) {
  return (vram_ptr) ((long)p - 0xb00000);
}

// Tile set configuration bits.
#define TILE_Stride_256    (1 << 3)

// ----------------------------------------------------------------------
//
// Bitmap plane
//
// ----------------------------------------------------------------------

typedef struct bitmap {
  uint8_t  control;
  vram_ptr start;
  uint8_t  x_offset;
  uint8_t  y_offset;
  uint16_t reserved;
} bitmap_t;

// ----------------------------------------------------------------------
//
// Sprites
//
// ----------------------------------------------------------------------

typedef struct sprite {
  union {
    struct {
      uint8_t enable : 1;
      uint8_t lut : 3;
      uint8_t depth : 3;
      uint8_t collision_enable : 1;
    };
    uint8_t control;
  };
  vram_ptr data;
  uint16_t x;
  uint16_t y;
} sprite_t;

#define SPRITE_SIZE 1024
#define SPRITE_COUNT 64
#define SPRITE_HEIGHT 32

// ----------------------------------------------------------------------
//
// VDMA
//
// ----------------------------------------------------------------------

typedef struct vdma {
  uint8_t control;
  union {
    uint8_t status;    // read
    uint8_t fill;      // write - fill byte
  };
  vram_ptr src;
  vram_ptr dst;
  union {
    uint32_t size;     // 1-D, size of transfer
    struct {
      uint16_t width;  // 2-D
      uint16_t height; // 2-D
    };
  };
  uint16_t src_stride; // 2-D
  uint16_t dst_stride; // 2-D
} vdma_t;

// Control bits
#define VDMA_CTRL_Enable     0x01 // Enabled the VDMA transfer block
#define VDMA_CTRL_1D_2D      0x02 // 0 - 1D (Linear) Transfer
                                  // 1 - 2D (Block) Transfer
#define VDMA_CTRL_TRF_Fill   0x04 // 0 - Transfer Src -> Dst
                                  // 1 - Fill Destination with "Byte2Write"
#define VDMA_CTRL_Int_Enable 0x08 // Set to 1 to Enable the Generation of
                                  // Interrupt when the Transfer is over.
#define VDMA_CTRL_SysRAM_Src 0x10 // Set to 1 to Indicate that the Source
                                  // is the System Ram Memory
#define VDMA_CTRL_SysRAM_Dst 0x20 // Set to 1 to Indicate that the Destination
                                  // is the System Ram Memory
#define VDMA_CTRL_Start_TRF  0x80 // Set to 1 To Begin Process, Need to Cleared
                                  // before, you can start another

// Status bits (read)
#define VDMA_STAT_Size_Err    0x01 // If Set to 1, Overall Size is Invalid
#define VDMA_STAT_Dst_Add_Err 0x02 // If Set to 1, Destination Address Invalid
#define VDMA_STAT_Src_Add_Err 0x04 // If Set to 1, Source Address Invalid
#define VDMA_STAT_VDMA_IPS    0x80 // If Set to 1, VDMA Transfer in Progress.
                // Do not attempt to access VRAM while a VDMA is in progress!

// Video DMA
#define VDMA ((vdma_t __far *)0xaf0400)

// 24-bit color
typedef struct color24 {
  uint8_t  blue;
  uint8_t  green;
  uint8_t  red;
} color24_t;

// ----------------------------------------------------------------------
//
// Vicky
//
// ----------------------------------------------------------------------

struct _Vicky {
  union {
    struct {
      uint16_t text_mode_enable         : 1;
      uint16_t text_mode_overlay_enable : 1;
      uint16_t graphic_mode_enable      : 1;
      uint16_t bitmap_engine_enable     : 1;
      uint16_t tile_engine_enable       : 1;
      uint16_t sprite_engine_enable     : 1;
      uint16_t gamma_enable             : 1;
      uint16_t display_sleep            : 1;
      uint16_t video_resolution         : 2;   // see VideoResolution_t below
    };
    uint16_t  master_control;
#define TEXT_MODE_ENABLE           0x00000001
#define TEXT_MODE_OVERLAY_ENABLE   0x00000002
#define GRAPHIC_MODE_ENABLE        0x00000004
#define BITMAP_ENGINE_ENABLE       0x00000008
#define TILE_ENGINE_ENABLE         0x00000010
#define SPRITE_ENGINE_ENABLE       0x00000020
#define GAMMA_ENABLE               0x00000040
#define DISPLAY_SLEEP              0x00000080
#define VIDEO_RESOLUTION_OFFSET    8
  };
  uint8_t   reserved_00;
  uint8_t   reserved_01;
  union {                     // Border control
    struct {
      uint8_t enable                 : 1;
      uint8_t                        : 3;
      uint8_t scroll_x               : 3;      // 0..7 scroll offset X
    };
    uint8_t   control;                         // combined border control bits
  } border;
  color24_t border_color;
  uint8_t   border_width;
  uint8_t   border_height;
  uint8_t   reserved_02[3];
  color24_t background_color;
  uint8_t   cursor_control;
  uint8_t   test_start;
  char      cursor_char;
  uint8_t   cursor_color;
  struct {
    uint32_t x:16;
    uint32_t y:16;
  } cursor;
  uint8_t   _line_interrupt_control[3];
  uint8_t   line_interrupt_control;  // bit 0 = line0, bit 1 = line1
  union {
    uint16_t vicky_chip_number;    // read
    uint16_t line_compare_value0;  // write
  };
  union {
    uint16_t vicky_chip_version;   // read
    uint16_t line_compare_value1;  // write
  };
};

typedef enum VideoResolution {
  Resolution_640x480, Resolution_800x600,
  Resolution_320x240, Resolution_400x300
} VideoResolution_t;

// ----------------------------------------------------------------------
//
// Color lookup table
//
// ----------------------------------------------------------------------

typedef struct color4 {
  uint8_t blue;
  uint8_t green;
  uint8_t red;
  uint8_t alpha;
} color4_t;

typedef struct lut {
  color4_t entries[256];
} lut_t;

#endif // __VICKY_H__
