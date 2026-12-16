#ifndef __SDC_H__
#define __SDC_H__

#include <stdint.h>

struct _SDC {
  uint8_t version;              // +0x00 ($AF:EA00)
  uint8_t control;              // +0x01 ($AF:EA01)
  uint8_t trans_type;           // +0x02 ($AF:EA02)
  uint8_t trans_control;        // +0x03 ($AF:EA03)
  uint8_t trans_status;         // +0x04 ($AF:EA04)
  uint8_t trans_error;          // +0x05 ($AF:EA05)
  uint8_t direct_access;        // +0x06 ($AF:EA06)
  uint32_t sd_addr;             // +0x07..+0x0A ($AF:EA07..$AF:EA0A) little-endian 32-bit!
  uint8_t spi_clk_del;          // +0x0B ($AF:EA0B)
  uint8_t _pad0[4];             // +0x0C..+0x0F
  uint8_t rx_fifo_data;         // +0x10 ($AF:EA10)
  uint8_t _pad1;                // +0x11
  uint8_t rx_fifo_cnt_hi;       // +0x12 ($AF:EA12) - big-endian count!
  uint8_t rx_fifo_cnt_lo;       // +0x13 ($AF:EA13)
  uint8_t rx_fifo_ctrl;         // +0x14 ($AF:EA14)
  uint8_t _pad2[11];            // +0x15..+0x1F
  uint8_t tx_fifo_data;         // +0x20 ($AF:EA20)
  uint8_t _pad3[3];             // +0x21..+0x23
  uint8_t tx_fifo_ctrl;         // +0x24 ($AF:EA24)
};

// .trans_type
#define SDC_TRANS_DIRECT      0x00   // 00 = Direct Access
#define SDC_TRANS_INIT_SD     0x01   // 01 = Init SD
#define SDC_TRANS_READ_BLK    0x02   // 10 = RW_READ_BLOCK (512 Bytes)
#define SDC_TRANS_WRITE_BLK   0x03   // 11 = RW_WRITE_SD_BLOCK

// .trans_control
#define SDC_TRANS_START       0x01

// .trans_status
#define SDC_TRANS_BUSY          0x80

// .trans_error
#define SDC_TRANS_INIT_NO_ERR   0x00   // Init Error Report [1:0]
#define SDC_TRANS_INIT_CMD0_ERR 0x01
#define SDC_TRANS_INIT_CMD1_ERR 0x02

#define SDC_TRANS_RD_NO_ERR     0x00   // Read Error Report [3:2]
#define SDC_TRANS_RD_CMD_ERR    0x04
#define SDC_TRANS_RD_TOKEN_ERR  0x08

#define SDC_TRANS_WR_NO_ERR     0x00   // Write Report Error  [5:4]
#define SDC_TRANS_WR_CMD_ERR    0x10
#define SDC_TRANS_WR_DATA_ERR   0x20
#define SDC_TRANS_WR_BUSY_ERR   0x30

#endif // __SDC_H__
