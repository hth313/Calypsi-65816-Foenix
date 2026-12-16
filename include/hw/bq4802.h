#ifndef __BQ4802_H__
#define __BQ4802_H__

#include <stdint.h>

struct _RTC {
  uint8_t time_seconds;
  uint8_t alarm_seconds;
  uint8_t time_minutes;
  uint8_t alarm_minutes;
  uint8_t time_hours;
  uint8_t alarm_hours;
  uint8_t time_days;
  uint8_t alarm_days;
  uint8_t dow;
  uint8_t month;
  uint8_t year;
  union {
    struct {
      uint8_t res    : 4;
      uint8_t wd     : 3;
      uint8_t        : 1;
    };
    uint8_t rates;
#define RTC_RATES_WD    0xf0
#define RTC_RATES_RS    0x0f
#define RTC_RATE_976us  0x06
#define RTC_RATE_4ms    0x08
#define RTC_RATE_15ms   0x0A
#define RTC_RATE_500ms  0x0F
  };
  union {
    struct {
      uint8_t abe    : 1;
      uint8_t pwrie  : 1;
      uint8_t pie    : 1;
      uint8_t aie    : 1;
      uint8_t        : 4;
    };
    uint8_t enables;
#define RTC_AIE         0x08
#define RTC_PIE         0x04
#define RTC_PWRIE       0x02
#define RTC_ABE         0x01
  };
  union {
    struct {
      uint8_t bvf    : 1;
      uint8_t pwrf   : 1;
      uint8_t pf     : 1;
      uint8_t af     : 1;
      uint8_t        : 4;
    };
    uint8_t flags;
#define RTC_AF          0x08
#define RTC_PF          0x04
#define RTC_PWRF        0x02
#define RTC_BVF         0x01
  };
  union {
    struct {
      uint8_t dse    : 1;
      uint8_t t12_24 : 1;
      uint8_t stopn  : 1;
      uint8_t uti    : 1;
      uint8_t        : 4;
    };
    uint8_t control;
#define RTC_UTI         0x08
#define RTC_STOP        0x04
#define RTC_2412        0x02
#define RTC_DSE         0x01
  };
  uint8_t century;
};

#endif // __BQ4802_H__
