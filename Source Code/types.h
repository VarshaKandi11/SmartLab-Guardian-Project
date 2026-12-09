//types.h
//Common data types used in the whole project
#ifndef TYPES_H  // Start the include guard so this header is processed only once.
#define TYPES_H  // Define TYPES_H for use in the project.

typedef unsigned char  u8;    //8-bit unsigned  (FIXED: was 'int' in test code)
typedef unsigned short u16;   //16-bit unsigned
typedef unsigned int   u32;   //32-bit unsigned
typedef char           s8;    //8-bit signed / character
typedef const char     cs8;   //constant character (for string literals)
typedef int            s32;   //32-bit signed
typedef float          f32;   //32-bit float

#endif  // End the conditional-compilation section.
