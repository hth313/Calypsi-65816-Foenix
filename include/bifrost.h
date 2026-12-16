#ifndef KERNEL_API_H
#define KERNEL_API_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#define MAX_PATH_LEN    256     /* Maximum length of a file path */

/*
 * File access mode and open method flags
 */
#define FSYS_READ               0x01
#define FSYS_WRITE              0x02
#define FSYS_OPEN_EXISTING      0x00
#define FSYS_CREATE_NEW         0x04
#define FSYS_CREATE_ALWAYS      0x08
#define FSYS_OPEN_ALWAYS        0x10
#define FSYS_OPEN_APPEND        0x30

/*
 * File attribute bits for directory entry
 */
#define FSYS_AM_RDO         0x01        /* Read only */
#define FSYS_AM_HID         0x02        /* Hidden */
#define FSYS_AM_SYS         0x04        /* System */
#define FSYS_AM_DIR         0x10        /* Directory */
#define FSYS_AM_ARC         0x20        /* Archive */

/*
 * Block devices
 */

#define BDEV_SD0 0
#define BDEV_SD1 1

/*
 * Type for directory information about a file
 */

typedef struct s_file_info {
  long size;
  unsigned short date;
  unsigned short time;
  unsigned char attributes;
  char name[MAX_PATH_LEN];
} t_file_info;


struct rtc_time {
  uint8_t year;   // Years since 2000
  uint8_t month;  // 1..12
  uint8_t day;    // 1..31
  uint8_t hour;   // 0..23
  uint8_t min;    // 0..59
  uint8_t sec;    // 0..59
};

// Interrupt handler.
typedef void (__attribute__((farfunc)) * irq_handler_t)(void);

#define SYSTEMCALL __attribute__((farfunc)) __attribute__((simple_call)) __attribute__((saveds))
#define JUMPTABLE_BASE 0x000500UL

#ifdef BUILDING_BIFROST_KERNEL
  #define SYSCALL_ENTRY(slot, ret, name, args, params) \
    SYSTEMCALL ret name args;
#else
  #define SYSCALL_ENTRY(slot, ret, name, args, params) \
    extern SYSTEMCALL ret name args; \
    static inline ret sys_ ## name args { \
      return ((__typeof__(name) __farfunc *)(JUMPTABLE_BASE + ((slot) * 4))) params; \
    }
#endif /* BUILDING_BIFROST_KERNEL */

#include "bifrost_syscalls.def"
#undef SYSCALL_ENTRY

#endif /* KERNEL_API_H */
