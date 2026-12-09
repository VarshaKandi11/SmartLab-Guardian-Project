//defines.h
//Generic bit/byte/nibble manipulation macros (register helpers)
#ifndef DEFINES_H  // Start the include guard so this header is processed only once.
#define DEFINES_H  // Define DEFINES_H for use in the project.

//set a particular bit
#define SETBIT(WORD,BIT)       ((WORD) |= (1U<<(BIT)))  // Define SETBIT for use in the project.

//clear a particular bit
#define CLRBIT(WORD,BIT)       ((WORD) &= ~(1U<<(BIT)))  // Define CLRBIT for use in the project.

//read a particular bit (returns 0 or 1)
#define READBIT(WORD,BIT)      (((WORD)>>(BIT))&1U)  // Define READBIT for use in the project.

//write one byte into a register field starting at STARTBIT
#define WRITEBYTE(WORD,STARTBIT,BYTE) \  // Define WRITEBYTE for use in the project.
        ((WORD)=(((WORD)&~(0xFFU<<(STARTBIT)))| \  // Assign the calculated or selected value to ((WORD).
        ((((unsigned int)(BYTE))&0xFFU)<<(STARTBIT))))  // Continue the current declaration or expression.

//write one nibble (4 bits) into a register field starting at STARTBIT
//(nibble is masked with 0x0F so that upper register bits are never touched)
#define WRITENIBBLE(WORD,STARTBIT,NIBBLE) \  // Define WRITENIBBLE for use in the project.
        ((WORD)=(((WORD)&~(0x0FU<<(STARTBIT)))| \  // Assign the calculated or selected value to ((WORD).
        ((((unsigned int)(NIBBLE))&0x0FU)<<(STARTBIT))))  // Continue the current declaration or expression.

//read one nibble (4 bits) from a register field starting at STARTBIT
#define READNIBBLE(WORD,STARTBIT) \  // Define READNIBBLE for use in the project.
        (((WORD)>>(STARTBIT))&0x0FU)  // Continue the current declaration or expression.
#endif  // End the conditional-compilation section.
