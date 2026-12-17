#ifndef __C256_H__
#define __C256_H__

#include <stddef.h>
#include <stdint.h>
#include <c256/dma.h>
#include <c256/interrupt.h>
#include <c256/network.h>
#include <c256/sdc.h>
#include <c256/timer.h>
#include <c256/vicky.h>
#include <hw/bq4802.h>
#include <hw/ps2.h>
#include <hw/sid.h>
#include <hw/uart.h>

struct GABE {
  union {
    struct {
      uint8_t control;          // $00:0000 (GABE master control)
#define GABE_CTRL_PWR_LED   0x01
#define GABE_CTRL_SDC_LED   0x04
#define GABE_CTRL_BUZZER    0x10
#define GABE_CTRL_WRM_RST   0x80
      uint8_t led_flash;        // $00:0001 (GABE_LED_FLASH_CTRL)
      uint16_t security_word;   // $00:0002..$00:0003
      union {                   // $00:0004..$00:0005 (LFSR seed / random value)
        uint16_t seed;
        uint16_t random;
      };
      union {                   // $00:0006 (LFSR control)
        struct {
          uint8_t lfsr_enable   : 1;
          uint8_t seed_write    : 1;
          uint8_t               : 5;
          uint8_t lfsr_done     : 1;
        };
        uint8_t lfsr_control;
#define LFSR_ENABLE     0x01
#define SEED_WRITE      0x02
#define LFSR_DONE       0x80
      };
      uint8_t system_status;    // $00:0007 (Machine ID / system status)
    };
    char _initial_skip[0x100];
  };
  union {
    struct {
      uint16_t umult_a;
      uint16_t umult_b;
      uint32_t umult_result;
      int16_t  smult_a;
      int16_t  smult_b;
      int32_t  smult_result;
      uint16_t udiv_dem;
      uint16_t udiv_num;
      uint16_t udiv_quot;
      uint16_t udiv_rem;
      int16_t  sdiv_dem;
      int16_t  sdiv_num;
      int16_t  sdiv_quot;
      int16_t  sdiv_rem;
      uint32_t add_a;
      uint32_t add_b;
      uint32_t add_result;
    } math;
    char _skip_math[0x40];
  };
  union {
    struct {
      InterruptController_t pending;    // 0x0140
      InterruptController_t polarity;
      InterruptController_t edge;
      InterruptController_t mask;
    } interrupt;
    char _skip_interrupt[0x20];
  };
  union {
    timer_t timer[3];                   // 0x0160..0x0177 (3 * 8 = 24 bytes)
    char _skip_timer[0x20];             // 0x0160..0x017F
  };
};

// In small memory model we only have bank 0, otherwise we need far addressing.
#if defined(__CALYPSI_DATA_MODEL_SMALL__)
#define __GABE_ATTR__
#else
#define __GABE_ATTR__ __attribute__((far))
#endif

#define GABE (* (volatile struct GABE __GABE_ATTR__ *)0x000000)

#define Math        GABE.math
#define Interrupt   GABE.interrupt
#define Timer       GABE.timer

#define GABE_MSTR_CTRL      (&GABE.control)
#define GABE_LED_FLASH_CTRL (&GABE.led_flash)

struct _C256_IO {
  union {                         // base registers
    struct _Vicky vicky;
    char _skip_vicky[0x0100];
  };
  union {
    bitmap_t bitmap[2];           // bitmap registers offset 0x0100
    char _skip_bitmap[0x100];
  };
  union {                         // $AF:0200..$AF:02FF: Tiles Control Registers
    struct {
      union {
        tilemap_t tilemap[4];     // $AF:0200..$AF:022F (4 * 12 = 48 bytes)
        char _skip_tilemap[0x80];
      };
      tileset_t tileset[8];       // $AF:0280..$AF:029F 8 tilesets
    };
    char _tile_control_skip[0x100];
  };
  char _collision[0x100];         // not implemented?
  union {                         // $AF:0400..$AF:04FF: VDMA & SDMA Control Registers
    struct {
      union {
        vdma_t vdma;              // $AF:0400..$AF:040F
        char _pad_vdma[0x20];     // $AF:0400..$AF:041F
      };
      sdma_t sdma;                // $AF:0420..$AF:0430
    };
    char _skip_vdma[0x100];
  };
  char mouse_pointer_data[2][0x100];
  union {
    struct {
      union {
        struct {
          uint16_t control;       // mouse
          uint16_t x;
          uint16_t y;
          uint8_t packet[3];
        } mouse;
        char _skip_mouse[11];
      };
      uint8_t model_major;        // C256 model major
      uint8_t model_minor;        // C256 model minor
      uint8_t fpga_dor;           // FPGA day of release
      uint8_t fpga_mor;           // FPGA month of release
      uint8_t fpga_yor;           // FPGA year of release
    };
    char _skip_mouse_rev[0x100];
  };
  union {
    struct _RTC rtc;
    char _skip_rtc[0x400];
  };
  union {
    sprite_t sprite[64];          // sprite registers offset 0x1000
    char _skip_sprite[0x200];
  };
  char _reserved2[0x200];
  union {
    struct {                      // C256U SimpleIO (subset of SuperIO
      char _skip0[0x60];          // $AF:1000..$AF:105F
      struct _PS2 ps2;            // $AF:1060..$AF:1064 (or +3 pad = 8 bytes)
      char _skip1[0x3F8 - 0x60 - sizeof(struct _PS2)]; // $AF:1068..$AF:13F7
      struct _UART16550 uart;         // $AF:13F8..$AF:13FF (8 bytes)
    };
    char _skip_superio[0x400];
  };
  char _reserved3[0x0b40];        // $AF:1400..$AF:1F3F
  color4_t text_fg_lut[16];       // $AF:1F40..$AF:1F7F (16 BGRA foreground colors)
  color4_t text_bg_lut[16];       // $AF:1F80..$AF:1FBF (16 BGRA background colors)
  char _reserved_1fc0[0x0040];    // $AF:1FC0..$AF:1FFF
  lut_t lut[8];                   // $AF:2000..$AF:3FFF (8 * 0x400 = 0x2000 bytes)
  char _reserved_4000[0x4000];    // $AF:4000..$AF:7FFF
  uint8_t font_set_0[0x0800];     // $AF:8000..$AF:87FF (256 * 8-byte font 0)
  uint8_t font_set_1[0x0800];     // $AF:8800..$AF:8FFF (256 * 8-byte font 1)
  char _reserved_9000[0x1000];    // $AF:9000..$AF:9FFF
  uint8_t text_ram[0x2000];       // $AF:A000..$AF:BFFF (Text character matrix)
  // $AF:C000..$AF:E1FF (0x2200 bytes total)
  union {                         // $AF:C000..$AF:E1FF (0x2200 bytes total)
    struct {
      uint8_t color_ram[0x2000];      // $AF:C000..$AF:DFFF (Text foreground/background attributes)
      char _reserved_e000[0x0200];    // $AF:E000..$AF:E1FF
    };
    struct {
      uint8_t gamma_blue[0x400];      // $AF:C000..$AF:C3FF
      uint8_t gamma_green[0x400];     // $AF:C400..$AF:C7FF
      uint8_t gamma_red[0x400];       // $AF:C800..$AF:CBFF
      uint8_t mouse_graphic[0x400];   // $AF:CC00..$AF:CFFF
      char _reserved_d000[0x1200];    // $AF:D000..$AF:E1FF
    };
  };
  union {                         // $AF:E200..$AF:E20F
    // AF E200 floating point
    char _skip_floating_point[0x10];
  };
  char _reserved_e210[0x1f0];     // $AF:E210..$AF:E3FF
  union {                         // $AF:E400..$AF:E47F
    struct _SID sid;
    char _skip_sid_left[0x80];
  };
  char _reserved_e480[0x380];     // $AF:E480..$AF:E7FF
  union {                         // $AF:E800..$AF:E9FF
    struct {
      uint8_t joy0;               // $AF:E800: Joystick port 0A
      uint8_t joy1;               // $AF:E801: Joystick port 0B
      uint8_t joy2;               // $AF:E802: Joystick port 1A
      uint8_t joy3;               // $AF:E803: Joystick port 1B
      uint8_t dip_switch;         // $AF:E804: User DIP switches
      uint8_t _pad_e805[0x0d];    // $AF:E805..$AF:E811
      uint8_t sdc_stat;           // $AF:E812: SD card present (bit 0) & write-protect (bit 1)
#define GABE_SDC_PRESENT 0x01     // 0 = Card present, 1 = No card
#define GABE_SDC_WPROT   0x02     // 0 = Writable, 1 = Write-protected
      uint8_t sys_stat;           // $AF:E813: System status flags
    };
    char _skip_gabe[0x200];
  };
  union {                         // $AF:EA00..$AF:EAFF
    struct _SDC sdc;              // $AF:EA00..$AF:EA24
    char _skip_sdc[0x100];
  };

  // AF F100 TI SN76489 PSG
};

// In the large and huge data model we default Near point to the I/O bank.
// provided that
#if defined(__CALYPSI_DATA_MODEL_FAR__) || defined(__CALYPSI_DATA_MODEL_HUGE__)
#define __IO __attribute__((near))
#else
#define __IO __attribute__((far))
#endif

#define C256_IO (* (volatile struct _C256_IO __IO *)0xaf0000)

#define VDMA                  C256_IO.vdma
#define SDMA                  C256_IO.sdma
#define RTC                  C256_IO.rtc
#define SDC                  C256_IO.sdc
#define PS2                  C256_IO.ps2
#define UART                 C256_IO.uart
#define Vicky                C256_IO.vicky
#define Sid                  C256_IO.sid

#endif // __C256_H__
