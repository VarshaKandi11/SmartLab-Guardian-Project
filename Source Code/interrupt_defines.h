//interrupt_defines.h
#ifndef INTERRUPT_DEFINES_H  // Start the include guard so this header is processed only once.
#define INTERRUPT_DEFINES_H  // Define INTERRUPT_DEFINES_H for use in the project.

//EINT0 : emergency switch
#define EINT0_PIN          1  // Define EINT0_PIN for use in the project.
#define EINT0_PIN_FUNC     0x0000000C   // P0.1 -> EINT0 (3 << 2)
#define EINT0_VIC_CHNO     14  // Define EINT0_VIC_CHNO for use in the project.

//EINT1 : RTC edit switch
#define EINT1_PIN          3  // Define EINT1_PIN for use in the project.
#define EINT1_PIN_FUNC     0x000000C0   // P0.3 -> EINT1 (3 << 6)
#define EINT1_VIC_CHNO     15  // Define EINT1_VIC_CHNO for use in the project.

#endif  // End the conditional-compilation section.
