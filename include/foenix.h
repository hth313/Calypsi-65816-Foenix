#if defined(__CALYPSI_TARGET_SYSTEM_C256__)
#include <c256.h>
#elif defined(__CALYPSI_TARGET_SYSTEM_F256__)
#include <f256.h>
#else
#error "Unknown target, use --target=c256 or --target=f256"
#endif
