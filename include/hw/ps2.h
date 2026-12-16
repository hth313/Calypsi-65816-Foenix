#ifndef __PS2_H__
#define __PS2_H__

#include <stdint.h>

struct _PS2 {
  uint8_t data;                   // Read: output buffer / Write: input buffer
#if defined(__CALYPSI_TARGET_SYSTEM_C256__)
  uint8_t _pad[3];                // C256: $AF:1060 data, $AF:1064 status/cmd
#endif
  union {
    uint8_t status;         // Read
    uint8_t cmd;            // Write
  };
};

// 8042 PS/2 Status Register Bits
#define PS2_STAT_OBF                0x01  // Output buffer full (data ready to read)
#define PS2_STAT_IBF                0x02  // Input buffer full (busy; wait before write)
#define PS2_STAT_SYS                0x04  // System flag (POST passed)
#define PS2_STAT_CMD                0x08  // Last write was command (1) vs. data (0)
#define PS2_STAT_INH                0x10  // Keyboard inhibit switch
#define PS2_STAT_AUX                0x20  // Output buffer data is from mouse (AUX)
#define PS2_STAT_TIMEOUT            0x40  // General timeout error
#define PS2_STAT_PARITY             0x80  // Parity error

// 8042 PS/2 Controller Commands (written to PS2.cmd)
#define PS2_CMD_READ_CONFIG         0x20  // Read 8042 controller command byte
#define PS2_CMD_WRITE_CONFIG        0x60  // Write 8042 controller command byte
#define PS2_CMD_DISABLE_AUX         0xa7  // Disable second (mouse) PS/2 port
#define PS2_CMD_ENABLE_AUX          0xa8  // Enable second (mouse) PS/2 port
#define PS2_CMD_TEST_AUX            0xa9  // Test second (mouse) PS/2 port (0x00 = OK)
#define PS2_CMD_SELF_TEST           0xaa  // 8042 controller self-test (returns 0x55)
#define PS2_CMD_TEST_KBD            0xab  // Test first (keyboard) PS/2 port (0x00 = OK)
#define PS2_CMD_DISABLE_KBD         0xad  // Disable first (keyboard) PS/2 port
#define PS2_CMD_ENABLE_KBD          0xae  // Enable first (keyboard) PS/2 port
#define MOUSE_CMD_PREFIX            0xd4  // Route next PS2.data write to mouse (AUX)

// PS/2 Device Response Bytes (read from PS2.data)
#define PS2_RESP_OK                 0x55  // 8042 controller self-test passed
#define PS2_RESP_BAT_OK             0xaa  // Basic Assurance Test passed
#define PS2_RESP_ACK                0xfa  // Command acknowledged
#define PS2_RESP_RESEND             0xfe  // Device requests command resend
#define PS2_RESP_ERROR              0xfc  // Self-test / command error

// PS/2 Mouse Device Commands (sent after MOUSE_CMD_PREFIX 0xD4)
#define MOUSE_CMD_RESET             0xff  // Reset mouse
#define MOUSE_CMD_RESEND            0xfe  // Resend last packet
#define MOUSE_CMD_SET_DEFAULTS      0xf6  // Set default sampling/resolution
#define MOUSE_CMD_DISABLE_REPORTING 0xf5  // Disable data reporting (stream mode)
#define MOUSE_CMD_ENABLE_REPORTING  0xf4  // Enable data reporting (stream mode)
#define MOUSE_CMD_SET_SAMPLE_RATE   0xf3  // Set sample rate (followed by rate byte)
#define MOUSE_CMD_GET_DEVICE_ID     0xf2  // Get device ID (0x00 = standard PS/2 mouse)
#define MOUSE_CMD_SET_REMOTE_MODE   0xf0  // Set remote (polled) mode
#define MOUSE_CMD_SET_WRAP_MODE     0xee  // Set wrap (echo) mode
#define MOUSE_CMD_RESET_WRAP_MODE   0xec  // Reset wrap mode
#define MOUSE_CMD_REQPACK           0xeb  // Read data (request single mouse packet)
#define MOUSE_CMD_SET_STREAM_MODE   0xea  // Set stream mode
#define MOUSE_CMD_STATUS_REQUEST    0xe9  // Status request (returns 3-byte status)
#define MOUSE_CMD_SET_RESOLUTION    0xe8  // Set resolution (followed by resolution byte)

// PS/2 Keyboard Device Commands (written directly to PS2.data)
#define KBD_CMD_RESET               0xff  // Reset keyboard and run BAT
#define KBD_CMD_RESEND              0xfe  // Resend last byte
#define KBD_CMD_SET_DEFAULTS        0xf6  // Set default typematic/scan code set
#define KBD_CMD_DISABLE             0xf5  // Disable scanning (keyboard stops sending keys)
#define KBD_CMD_ENABLE              0xf4  // Enable scanning (keyboard resumes sending keys)
#define KBD_CMD_SET_TYPEMATIC       0xf3  // Set typematic rate/delay (followed by data byte)
#define KBD_CMD_READ_ID             0xf2  // Read 2-byte keyboard ID
#define KBD_CMD_SET_SCANCODE        0xf0  // Get/set scan code set (followed by 0, 1, 2, or 3)
#define KBD_CMD_ECHO                0xee  // Diagnostic echo (returns 0xEE)
#define KBD_CMD_SET_LEDS            0xed  // Set Scroll/Num/Caps Lock LEDs (followed by bitmask)

#endif // __PS2_H__
