#ifndef __FOENIX_INTERRUPT_CONTROLLER_H__
#define __FOENIX_INTERRUPT_CONTROLLER_H__

#include <stdint.h>

typedef struct InterruptControllerPending {
  uint8_t reg0;
  uint8_t reg1;
  uint8_t reg2;
  uint8_t reg3;
} InterruptController_t;

enum interrupt {
  // Register 0 bits
  InterruptStartOfFrame, InterruptStartOfLine, InterruptTimer0, InterruptTimer1,
  InterruptTimer2, InterruptRTC, InterruptFloppy, InterruptMouse,
  // Register 1 bits
  InterruptKeyboard, InterruptSpriteCollision, InterruptBitmapCollision, InterruptSerial2,
  InterruptSerial1, InterruptMIDI, InterruptParallel, InterruptSD,
  // Register 2 bits
  InterruptOPL3, InterruptGabe0, InterruptGabe1, InterruptVdma,
  InterruptTileCollision, InterruptGabe2, InterruptExternalExpansion, InterruptInsertSD,
  // Register 3 bits
  InterruptOPN2, InterruptOPM, InterruptIDE
};

typedef enum InterruptEnable {
  EnabledInterrupt, DisabledInterrupt
} InterruptEnable_t;

#define VectorCOP    (*(void**) 0x00ffe4)
#define VectorBRK    (*(void**) 0x00ffe6)
#define VectorABORT  (*(void**) 0x00ffe8)
#define VectorNMI    (*(void**) 0x00ffea)
#define VectorIRQ    (*(void**) 0x00ffee)

#endif // __FOENIX_INTERRUPT_CONTROLLER_H__
